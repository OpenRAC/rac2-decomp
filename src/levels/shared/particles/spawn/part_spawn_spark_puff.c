#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    f32 f[4];
} Vector;

extern void moby_mark_spawned(void *moby); /* deletes the moby */
extern int PlayMobySound(int sound, int flags, Moby *moby);

/* ---- The spark puff ---- */

extern float coll_get_ground_height_at_position(f32 *position, f32 *out);
extern void *part_spawn_bubble(f32 *position, f32 *velocity, float size, float surface_z);
/* KEPT: the linker names of retail for these helpers. */
extern void func_00282D30_7(void *out, void *vector, float scale); /* FastVecScale */
extern float func_002A7878_1(float low, float high); /* math_random_float_range */

/* One time in five, spawns a bubble at the moby that flies with a quarter of its velocity. */
void part_spawn_spark_puff(Moby *moby)
{
    f32 velocity[4];
    float surface_z;
    f32 *moby_velocity = moby->pvars;

    if (math_random_int_below(5)) {
        return;
    }
    surface_z = coll_get_ground_height_at_position(moby->position, velocity);
    func_00282D30_7(velocity, moby_velocity, 0.25f);
    part_spawn_bubble(moby->position, velocity, func_002A7878_1(0.05f, 0.1f) * 210000.0f /* PARTICLE_SIZE_ONE */,
                      surface_z);
}

/* ---- The drifting spark ---- */

typedef struct {
    int values[4];
} SparkColors;

/* Its own data. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 spin[2]; /* radians a frame, for the first two angles */
    /* 0x18 */ s16 timer; /* in frames */
    /* 0x1A */ s16 life; /* what the timer started with (assumed) */
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 sheds_half; /* not 0: it sheds sparks in half of the frames */
} DriftingSparkVars;

/* Moby.unk_BC of a drifting spark: the other bits say how the colours are swapped. */
#define SPARK_SHEDS 1

extern SparkColors g_spark_particle_colors;
extern int gfx_swap_packed_color_channels(int color, int order);
extern void *part_spawn_scaling(void *position, void *velocity, int color, int end_color, int life, int size_start,
                                int size_gain, int adds);
extern void moby_mix_on_inner_data(void *moby, void *out, void *velocity, float gravity);
extern int FastDecTimer(void *timer);

/* Updates a spark that falls while it turns and sheds small coloured ones. It shrinks in the last quarter of its life,
   and is deleted when that is over or when it leaves the map. */
void spark_particle_update(Moby *moby)
{
    SparkColors colors;
    Vector velocity, random;
    DriftingSparkVars *vars = moby->pvars;
    int sheds = 1;

    if (vars->sheds_half != 0) {
        if (math_random_int_below(2)) {
            sheds = 0;
        }
    }
    if ((moby->unk_BC & SPARK_SHEDS) && sheds) {
        int color;

        colors = g_spark_particle_colors;
        random.q = 0;
        random.f[0] = math_random_float_range(-1.0f, 1.0f);
        random.f[1] = math_random_float_range(-1.0f, 1.0f);
        random.f[2] = math_random_float_range(-1.0f, 1.0f);
        velocity.q = random.q;
        vec_scale_to_length(&velocity, &velocity, 1.0f / 60.0f);
        if (moby->unk_BC & 0xFE) {
            color = gfx_swap_packed_color_channels(colors.values[math_random_int_below(4)], moby->unk_BC >> 1);
            part_spawn_scaling(moby->position, &velocity, color,
                               gfx_swap_packed_color_channels(0x4FFF, moby->unk_BC >> 1), 45, 50, 120, 1);
        } else {
            part_spawn_scaling(moby->position, &velocity, colors.values[math_random_int_below(4)], 0x4FFF, 45, 50, 120,
                               1);
        }
    }
    moby->rot[0] = FastAddRotations(moby->rot[0], vars->spin[0]);
    moby->rot[1] = FastAddRotations(moby->rot[1], vars->spin[1]);
    FastVecAdd(moby->position, moby->position, vars->velocity);
    moby_mix_on_inner_data(moby, vars->velocity, vars->velocity, 0.0040555559f);
    if ((moby->position[0] < 0.0f) || (moby->position[1] < 0.0f) || (moby->position[2] < 0.0f)) {
        moby_mark_spawned(moby);
        return;
    }
    if (vars->timer < vars->life / 4) {
        float frames_left = IntToFloat(vars->timer);

        moby->scale = vars->scale * frames_left / IntToFloat(vars->life / 4);
    }
    if (FastDecTimer(&vars->timer)) {
        moby_mark_spawned(moby);
    }
}

/* ---- The tether ---- */

/* The own data of the tether's holder: first the fields of the tether, later on the saved lighting. */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *owner;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    u8 unk_10[0x20];
    /* 0x30 */ float fog_near;
    /* 0x34 */ float fog_far;
    /* 0x38 */ float fog_near_intensity;
    /* 0x3C */ float fog_far_intensity;
    /* 0x40 */ u8 fog_color_r;
    /* 0x41 */ u8 fog_color_g;
    /* 0x42 */ u8 fog_color_b;
} HolderVars;

/* What tether_release lets go of. */
typedef struct {
    /* 0x00 */ Moby *holder;
    u8 unk_04[0x10];
    /* 0x14 */ s32 camera_value; /* passed to cam_pick_state_from_hero_turn */
    u8 unk_18[0x34];
    /* 0x4C */ s32 table_entry; /* passed to table_clear_entry_flag */
} Tether;

extern int g_lighting_saved_flag __attribute__((section(".sdata")));
extern float g_fog_near __attribute__((section(".sdata")));
extern float g_fog_far __attribute__((section(".sdata")));
extern float g_fog_near_intensity __attribute__((section(".sdata")));
extern float g_fog_far_intensity __attribute__((section(".sdata")));
extern u8 g_fog_color_r __attribute__((section(".sdata")));
extern u8 g_fog_color_g __attribute__((section(".sdata")));
extern u8 g_fog_color_b __attribute__((section(".sdata")));
extern float g_light_far_param __attribute__((section(".sdata")));
extern float g_light_falloff_param __attribute__((section(".sdata")));
extern int g_light_scale_first __attribute__((section(".sdata")));
extern int g_light_distance_param __attribute__((section(".sdata")));
extern int g_light_scale_second __attribute__((section(".sdata")));
extern int D_18C0A0; /* 0x2280 in the hero's record; its meaning is not known */
extern int g_hero_ledge_move_flag;
extern int g_tether_fin_counter;
extern Moby *func_0029EFD0_1(int oclass); /* CreateMoby. KEPT: retail's linker name. */
extern void SetBackgroundColor(int red, int green, int blue);
extern void cam_pick_state_from_hero_turn(int value);
extern int hero_l00_set_move_state(int state, int force);
extern void level_restore_lighting(Moby *moby, int mode);
extern void level_clear_second_table_entry(void);
extern void table_clear_entry_flag(int entry);

/* Creates the hidden holder of a tether (moby class 167) for an owner. Returns it, or 0. */
Moby *tether_create_holder(void *owner)
{
    Moby *moby = func_0029EFD0_1(0xA7 /* moby class 167 */);
    HolderVars *vars;

    if (moby != 0) {
        vars = moby->pvars;
        vars->owner = owner;
        vars->unk_00 = 0;
        vars->unk_08 = 0;
        vars->unk_0C = 0;
        moby->update_dist = 0xFF;
        moby->draw_dist = 126;
        moby->in_view = 0;
        moby->state = 0;
    }
    return moby;
}

/* Saves the fog of the level in the moby's own data and sets a dim green one that starts near the camera. */
void level_save_and_dim_lighting(Moby *moby)
{
    HolderVars *saved = moby->pvars;
    float saved_near = g_fog_near;
    float saved_far = g_fog_far;
    float saved_near_intensity = g_fog_near_intensity;
    float saved_far_intensity = g_fog_far_intensity;

    g_lighting_saved_flag = 1;
    saved->fog_near = saved_near;
    saved->fog_far = saved_far;
    saved->fog_near_intensity = saved_near_intensity;
    saved->fog_far_intensity = saved_far_intensity;
    saved->fog_color_r = g_fog_color_r;
    saved->fog_color_g = g_fog_color_g;
    saved->fog_color_b = g_fog_color_b;
    g_fog_color_r = 64;
    g_fog_color_g = 96;
    g_fog_color_b = 64;
    g_fog_near = 0.0f;
    g_fog_far = 131072.0f; /* 128 * 1024 */
    g_fog_near_intensity = 255.0f;
    g_light_far_param = 147456.0f; /* 144 * 1024 */
    g_light_falloff_param = 144.0f;
    g_light_scale_second = 144;
    g_light_scale_first = 144;
    g_light_distance_param = 0x50000;
    g_fog_far_intensity = 0.0f;
    SetBackgroundColor(g_fog_color_r, g_fog_color_g, g_fog_color_b);
}

/* Ends a tether: the hero and the camera are free again, the old lighting comes back and the moby is deleted. */
void tether_release(Moby *moby_arg, Tether *tether_arg)
{
    Tether *tether = tether_arg;
    Moby *moby = moby_arg;
    HolderVars *vars = tether->holder->pvars;

    if (vars != 0) {
        vars->owner = 0;
    }
    D_18C0A0 = 0;
    /* KEPT: a plain word: as a field of the struct it is read before the store above. */
    cam_pick_state_from_hero_turn(*(s32 *)((char *)tether + 0x14));
    tether->camera_value = 0;
    hero_l00_set_move_state(0, 1);
    level_restore_lighting(moby, 1);
    level_clear_second_table_entry();
    table_clear_entry_flag(tether->table_entry);
    moby_mark_spawned(moby);
    g_hero_ledge_move_flag = 0;
}

/* The own data of a fin piece. */
typedef struct {
    s32 unk_00;
    /* 0x04 */ s32 phase; /* 0 to FIN_PHASE_ONE */
    /* 0x08 */ Moby *owner;
    /* 0x0C */ f32 size; /* it also sets how fast the piece turns */
} FinVars;

/* The part of the moby's class that this file reads. */
typedef struct {
    u8 unk_00[0x24];
    /* 0x24 */ f32 scale;
} MobyClass;

#define FIN_PHASE_ONE 0x1000
#define FIN_PHASE_STEP 0xC0
#define MOBY_FLAGS_HIDDEN 0x41 /* Moby.flags; bit 0 hides it (assumed) */

/* KEPT: the linker names of retail for these helpers. What each one is comes from its use here (assumed). */
extern void func_310440(void *moby); /* moby_mark_spawned */
extern void func_310838(void *pclass, int part, int delta); /* moves the texture of the class */
extern float func_31A7C0(float low, float high); /* math_random_float_range */
extern float func_31F1C8(float value); /* makes a turn from the size */
extern float func_2EF0F8(float a, float b); /* FastAddRotations */
extern void func_312D18(Moby *moby); /* the last step of the update */
extern void func_002A10E8(Moby *moby); /* these two set up a new moby (assumed) */
extern void func_002A0F48(Moby *moby);

/* Updates a fin piece: it is hidden when its owner is and deleted with it. Its texture moves, its size flickers and it
   turns. */
void tether_fin_piece_update(Moby *moby)
{
    FinVars *vars = moby->pvars;
    Moby *owner = vars->owner;
    u8 owner_state = owner->state;

    if ((owner_state == 0) || ((owner_state & 0xF0) == 0xF0)) {
        func_310440(moby);
        return;
    }
    if (owner != 0) {
        if ((moby->flags & 1) != (owner->flags & 1)) {
            u16 flags = moby->flags & 0xFFFE;

            moby->flags = flags;
            flags |= vars->owner->flags & 1;
            moby->flags = flags;
        }
    }
    if (g_tether_fin_counter < 25) {
        moby->flags |= MOBY_FLAGS_HIDDEN;
    }
    {
        int phase = vars->phase;
        int next_phase = phase - FIN_PHASE_STEP;
        int delta = -FIN_PHASE_STEP;

        vars->phase = next_phase;
        if (next_phase >= FIN_PHASE_ONE + 1) {
            delta = -FIN_PHASE_STEP - FIN_PHASE_ONE;
            vars->phase = phase - FIN_PHASE_STEP - FIN_PHASE_ONE;
        } else if (next_phase < 0) {
            delta = FIN_PHASE_ONE - FIN_PHASE_STEP;
            vars->phase = phase + (FIN_PHASE_ONE - FIN_PHASE_STEP);
        }
        func_310838(moby->pclass, 0, delta);
    }
    moby->scale = ((MobyClass *)moby->pclass)->scale * vars->size * func_31A7C0(0.5f, 1.0f);
    moby->rot[1] = func_2EF0F8(moby->rot[1], func_31F1C8(vars->size));
    func_312D18(moby);
}

/* Creates a fin piece (moby class 179) that points the way its owner does. Returns it, or 0. */
Moby *tether_create_fin_piece(Moby *owner_arg)
{
    Moby *owner = owner_arg;
    Moby *moby = func_0029EFD0_1(0xB3 /* moby class 179 */);

    if (moby != 0) {
        FinVars *vars = moby->pvars;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->flags = 0x204;
        moby->alpha = 0x50;
        moby->state = 0;
        vars->owner = owner;
        vec_clear_128(moby->rot);
        *(TI128 *)moby->rot_rows[0] = *(TI128 *)owner->rot_rows[0];
        *(TI128 *)moby->rot_rows[1] = *(TI128 *)owner->rot_rows[1];
        *(TI128 *)moby->rot_rows[2] = *(TI128 *)owner->rot_rows[2];
        func_002A10E8(moby);
        func_002A0F48(moby);
    }
    return moby;
}

/* ---- The Bomb Glove and the Decoy Glove ---- */

/* The own data of both gloves. */
typedef struct {
    /* 0x00 */ f32 target_point[4]; /* where the throw will land */
    /* 0x10 */ f32 target_normal[4]; /* of the surface there */
    /* 0x20 */ s32 timer; /* in frames */
    /* 0x24 */ s32 has_target;
} GloveVars;

/* Moby.state of a glove. */
enum GloveState {
    GLOVE_STARTS = 0,
    GLOVE_WAITS = 1, /* for the button */
    GLOVE_SWINGS = 2,
    GLOVE_RECOVERS = 3
};

/* The part of the hero's record that this file reads. */
typedef struct {
    u8 unk_0000[0x760];
    /* 0x0760 */ f32 aim_axis[4];
    u8 unk_0770[0xAC0];
    /* 0x1230 */ u32 fire_buttons;
    u8 unk_1234[0xC];
    /* 0x1240 */ s32 state_frames; /* how long it is in this state (assumed) */
    u8 unk_1244[0x1050];
    /* 0x2294 */ s32 state;
    u8 unk_2298[0x24];
    /* 0x22BC */ u8 is_busy; /* (assumed) */
    u8 unk_22BD[0x277];
    /* 0x2534 */ s32 throw_delay; /* in frames (assumed) */
} HeroState;

typedef struct {
    float values[3];
} QuerySettings;

/* The part of the pad's record that this file reads. */
typedef struct {
    u8 unk_000[0x1A0];
    /* 0x1A0 */ u32 held;
    /* 0x1A4 */ u32 pressed;
} PadState;

#define THROW_STATE 29 /* HeroState.state in which the throw is faster and has to wait (assumed) */
#define THROW_GRAVITY 0.003055555745959282f
#define ANGLE_22_5 0.3926991f /* 22.5 degrees */
#define ANGLE_45 0.7853982f /* 45 degrees */

extern HeroState g_hero_state;
extern PadState g_pad_state;
extern unsigned int g_pad_pressed_flags;
extern QuerySettings g_fin_query_settings;
extern void CalculateAimedLaunchVelocity(void *out, void *from, void *target, float a3, float speed, float a5,
                                         float gravity, void *a7);
extern int coll_trace_projectile_to_impact(void *from, void *velocity, void *point, void *normal, void *moby, int a5,
                                           int a6, float gravity);
extern int math_fast_float_d(int *timer); /* counts a timer down; not 0 when it is over (assumed) */
extern int weapon_spend_ammo(int weapon, int amount); /* weapon: -1 is the one in the hand (assumed) */
extern void cancel_hero_item_animation(void);
extern void start_equipped_item_animation(void);
extern Moby *SelectBestTargetInCone(void *position, void *axis, int *found_count, void *a3, int a4, int a5,
                                    float yaw_limit, float pitch_limit, float range, float a9, float a10, int a11,
                                    void *settings);
extern Moby *part_l00_spawn_spinning_debris(f32 *position, f32 *velocity); /* the thrown bomb (assumed) */
extern Moby *decoy_create_projectile(f32 *position, f32 *velocity);
extern void part_draw_spinning_billboard_pair(float scale, void *position, void *normal, int *colors);
extern void func_002FDBD8_1(float scale, void *position, void *normal, int *colors); /* the same */
/* KEPT: retail's linker names. Both have a function called later to draw the moby (assumed). */
extern void ref_L00_00397E60_00(void *draw, void *moby);
extern void ref_L00_0039D110_00(void *draw, void *moby);
extern void bomb_glove_draw_projectile(Moby *moby);
extern void decoy_glove_draw_projectile(Moby *moby);

/* Updates the Bomb Glove in the hero's hand and shows where the throw will land. With the button held it throws 20
   frames later, and it is ready again 10 frames after that. */
void UpdateAimedProjectileLauncher(Moby *moby)
{
    GloveVars *vars = moby->pvars;
    f32 position[4];
    QuerySettings settings;
    f32 velocity[4];
    int found_count;
    Moby *target;
    int is_ready;

    moby_transform_joint_to_world(moby, 0, position);
    settings = g_fin_query_settings;
    target = SelectBestTargetInCone(moby->position, g_hero_state.aim_axis, &found_count, 0, 0, 0, ANGLE_22_5, ANGLE_45,
                                    11.1f, 0.0f, 0.0f, 0, &settings);
    CalculateAimedLaunchVelocity(velocity, position, target, 1.5f, g_hero_state.state == THROW_STATE ? 11.0f : 10.0f,
                                 0.16666667f, THROW_GRAVITY, 0);
    is_ready = 1;
    vars->has_target = coll_trace_projectile_to_impact(position, velocity, vars->target_point, vars->target_normal,
                                                       moby, 0, 0, THROW_GRAVITY);
    if (g_hero_state.state == THROW_STATE) {
        if (!math_fast_float_d(&g_hero_state.throw_delay)) {
            is_ready = 0;
        }
    } else {
        g_hero_state.throw_delay = 40;
    }
    switch (moby->state) {
    case GLOVE_STARTS:
        moby->state = GLOVE_WAITS;
        vars->has_target = 0;
        /* fall through */
    case GLOVE_WAITS:
        if (((g_pad_state.held & g_hero_state.fire_buttons) == 0) || g_hero_state.is_busy
            || (g_hero_state.state_frames < 23) || !is_ready) {
            break;
        }
        if (weapon_spend_ammo(-1, 1)) {
            start_equipped_item_animation();
            moby->state = GLOVE_SWINGS;
            vars->timer = 20;
            break;
        }
        if (g_pad_state.pressed & g_hero_state.fire_buttons) {
            PlayMobySound(2, 0, moby);
        }
        break;
    case GLOVE_SWINGS:
        if (!math_fast_float_d(&vars->timer)) {
            break;
        }
        part_l00_spawn_spinning_debris(position, velocity)->parent = moby;
        cancel_hero_item_animation();
        moby->state = GLOVE_RECOVERS;
        vars->timer = 10;
        break;
    case GLOVE_RECOVERS:
        if (math_fast_float_d(&vars->timer)) {
            moby->state = GLOVE_WAITS;
        }
        break;
    }
    ref_L00_00397E60_00(bomb_glove_draw_projectile, moby);
}

/* Draws the mark where the Bomb Glove's throw will land. */
void bomb_glove_draw_projectile(Moby *moby)
{
    GloveVars *vars = moby->pvars;

    if (vars->has_target != 0) {
        part_draw_spinning_billboard_pair(1.0f, vars->target_point, vars->target_normal, 0);
    }
}

/* Updates the Decoy Glove in the hero's hand and shows where the throw will land. With the button held it throws 20
   frames later, and it is ready again 10 frames after that. */
void UpdateProjectileLauncher(Moby *moby)
{
    GloveVars *vars = moby->pvars;
    f32 position[4], velocity[4];
    int is_ready;

    moby_transform_joint_to_world(moby, 0, position);
    CalculateAimedLaunchVelocity(velocity, position, 0, 1.5f, g_hero_state.state == THROW_STATE ? 11.0f : 5.0f,
                                 0.16666667f, THROW_GRAVITY, 0);
    is_ready = 1;
    vars->has_target = coll_trace_projectile_to_impact(position, velocity, vars->target_point, vars->target_normal,
                                                       moby, 0, 0, THROW_GRAVITY);
    if (g_hero_state.state == THROW_STATE) {
        if (!math_fast_float_d(&g_hero_state.throw_delay)) {
            is_ready = 0;
        }
    } else {
        g_hero_state.throw_delay = 40;
    }
    switch (moby->state) {
    case GLOVE_STARTS:
        moby->state = GLOVE_WAITS;
        vars->has_target = 0;
        /* fall through */
    case GLOVE_WAITS:
        if (((g_pad_pressed_flags & g_hero_state.fire_buttons) == 0) || g_hero_state.is_busy
            || (g_hero_state.state_frames < 9) || !is_ready) {
            break;
        }
        if (weapon_spend_ammo(-1, 1)) {
            start_equipped_item_animation();
            moby->state = GLOVE_SWINGS;
            vars->timer = 20;
            break;
        }
        PlayMobySound(2, 0, moby);
        break;
    case GLOVE_SWINGS:
        if (!math_fast_float_d(&vars->timer)) {
            break;
        }
        decoy_create_projectile(position, velocity)->parent = moby;
        cancel_hero_item_animation();
        moby->state = GLOVE_RECOVERS;
        vars->timer = 10;
        break;
    case GLOVE_RECOVERS:
        if (math_fast_float_d(&vars->timer)) {
            moby->state = GLOVE_WAITS;
        }
        break;
    }
    ref_L00_0039D110_00(decoy_glove_draw_projectile, moby);
}

/* Draws the mark where the Decoy Glove's throw will land. */
void decoy_glove_draw_projectile(Moby *moby)
{
    GloveVars *vars = moby->pvars;

    if (vars->has_target != 0) {
        func_002FDBD8_1(1.0f, vars->target_point, vars->target_normal, 0);
    }
}

/* ---- The Helipack ---- */

#define HERO_FLIES 8 /* HeroState.state with the Helipack open (assumed) */
#define HELIPACK_SPINS 6 /* its animation (assumed) */

extern int D_18C0B4; /* HeroState.state */
extern void anim_start_blended(Moby *moby, int seq, int frame, int blend_frames);

/* Updates the Helipack: while the hero flies, it plays its flying animation. */
void helipack_update(Moby *moby)
{
    if (D_18C0B4 == HERO_FLIES) {
        if (moby->next_seq != HELIPACK_SPINS) {
            anim_start_blended(moby, HELIPACK_SPINS, 0, 10);
        }
    }
}

/* ---- A fading moby ---- */

/* Updates a moby that grows by 2.5% each frame while it fades, and deletes it when it can hardly be seen. */
void part_update_fading_shrinking(Moby *moby)
{
    moby->scale *= 1.025f;
    moby->alpha -= 3;
    if (moby->alpha < 4) {
        moby_mark_spawned(moby);
    }
}
