#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FollowerVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x47];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 pad_9A[0x2];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x174];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ u8 pad_230[0x1C];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x4];
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x10];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ u8 pad_278[0x30];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 pad_2B0[0x8C];
    /* 0x33C */ s32 unk_33C;
} FollowerVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakEffectGroupVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 pad_15[0x3];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ s32 cuboid_index;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 sound;
} NotakEffectGroupVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakObjectRingVars {
    /* 0x00 */ u8 pad_00[0x120];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ f32 unk_128;
} NotakObjectRingVars;



extern char *g_moby_l06_table __attribute__((sda));

extern u8 *g_group_l06_id_lists[];
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern int math_random_int_range(int, int);
extern int PlayMobySound(int, int, char *);
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[];
extern char *g_path_list[];
extern float path_l01_compute_segment_lengths(char *);
extern void FastMemSet(char *, int, int);
extern int actor_choose_path_goal(char *);
extern int moby_apply_damage_to_object(char *, char *, int);
extern void trigger_linked_object(char *);
extern void math_update_wrapped_angle_offset(char *, char *, char *, float, float, float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);
extern char g_effect_target_records[], g_hero_l06_position[];
extern char g_effect_items[], g_effect_models[], g_effect_data[], g_effect_aux_buffer[], g_effect_more_data[];
extern int g_effect_group_counts[] SDATA(D_L06_001B1858);
extern int g_effect_context_a SDATA(D_L06_001B187C);
extern int g_effect_context_b SDATA(D_L06_001B1880);
extern void effect_pool_clear(void), gfx_add_draw_callback_third(void);
extern int snd_start_in_slot(int, int, char *);
extern void snd_stop_voice(int);
extern void water_init_object(void *), water_update_controller(void *), water_advance_controller_state(void *), water_update_ripple_patches(void *);
extern void water_add_splash_entry(char *, float);
extern float math_fabs(float);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern int IsPointInCuboid(char *, int);
typedef struct {
    int kind, count; char *items, *models, *data; int *states; char *aux, *more;
    int *a, *b; unsigned char *owner; void (*update)(void), (*callback)(void);
} Context;

/* Marks every actor in the object's group as alerted. */
void actor_alert_group(Moby *moby)
{
    char *moby_base;
    u8 *id_cursor;
    u8 *id_list;

    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_group_l06_id_lists[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_base = g_moby_l06_table;
    for (;;) {
        Moby *other = moby_base + ((*(unsigned short *)id_cursor & 0x7FFF) << 8);

        if ((signed char)other->state >= 0) {
            if (other->oclass == 0xBBA /* moby class 3002 */) {
                *(int *)(other->pvars + 0x258) = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}

extern int g_moby_l06_group_count;
extern char *g_path_record_table;
extern float g_creature_wander_time_a __attribute__((sda));
extern char g_str_notak_debug_a[];
extern char g_str_notak_debug_b[];
extern void STUB_printf(const char *, ...);
extern void raise_kernel_trap(void);
extern int FloatToInt(float);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
/* Alerts the actors in the object's group and tells its marker objects to light up. */
extern void actor_alert_group_and_markers(Moby *);
extern void moby_l06_explode_and_remove(char *);
extern void SetDeathBits(void *, int, int);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern void DeleteMoby(void *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);

/* A Notak enemy's update (spawn-time setup, then the shared distance, target and ground
   checks). The fields are indexed through typed pointers so their MEMs are in-struct: the
   sda and table loads after the angle call may then move above the word stores, as in
   retail. The setup's store order is the one that gives retail's schedule and FP registers. */
#define B(o) (v[o])
#define H(o) (((short *)v)[(o) / 2])
#define I(o) (((int *)v)[(o) / 4])
#define F(o) (((float *)v)[(o) / 4])

void notak_enemy_update(Moby *moby)
{
    u8 *v = moby->pvars;
    int hit_result;

    if (moby->state == 0) {
        char *path_record;

        if (g_moby_l06_group_count < moby->group) {
            STUB_printf(g_str_notak_debug_a);
            STUB_printf(g_str_notak_debug_b);
            raise_kernel_trap();
        }
        moby->update_dist = 0x40;
        qcopy(v + 0x2E0, moby->position);
        F(0x324) = 1.0f;
        B(0x48) = FloatToInt(15.0f);
        B(0x4A) = FloatToInt(4.8f);
        H(0x88) = 0;
        B(0x60) = 8;
        I(0x98) = 3;
        F(0x108) = 0.5f;
        F(0x80) = 0.2f;
        F(0x84) = 0.2f;
        B(0x28) = 3;
        F(0x30) = 0.333f;
        F(0x8C) = 0.4f;
        F(0x100) = F(0x324) * 0.6f;
        F(0x134) = 0.05f;
        F(0x104) = F(0x324) * 0.5f;
        F(0x10C) = 0.5f;
        I(0x138) |= 0x80;
        F(0x110) = 1.57079649f;
        F(0x130) = 0.52359885f;
        F(0x1DC) = math_random_signed_float_range(18.0f, 22.0f) * 0.0174532942f;
        B(0x1E8) = 7;
        B(0x1E9) = 6;
        H(0x1E2) = 120;
        H(0x1E4) = 180;
        F(0x1D4) = 3.0f;
        F(0x1D0) = g_creature_wander_time_a * 0.0166666675f;
        path_record = g_path_record_table + I(0x210) * 0x30;
        if (*(short *)(path_record + 0x30) != 0)
            I(0x13C) = **(int **)(path_record + 0x3C);
        F(0x328) = math_random_angle();
        if (I(0x214) != 0) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state((char *)moby, 9, 4);
            if (moby->next_seq != 10)
                anim_start_blended((char *)moby, 10, 0, 0);
        } else {
            moby_set_state((char *)moby, 1, 0);
            if (moby->next_seq != 0)
                anim_start_blended((char *)moby, 0, 0, 0);
        }
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_hero_l06_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    hit_result = moby_apply_damage_to_object((char *)moby, (char *)(v + 0x50), 0);
    if (hit_result != 0) {
        actor_alert_group_and_markers(moby);
        if (hit_result >= 4)
            moby_l06_explode_and_remove((char *)moby);
    }
    if (moby->position[2] < 48.0f) {
        SetDeathBits(moby, 0, 3);
        part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
        DeleteMoby(moby);
    } else if (moby->behavior != 3 && moby->behavior != 4) {
        H(0x314) = weapon_select_aim_target(moby, I(0x210), 16.0f, 0.0f, 0, 0);
    }
}

#undef B
#undef H
#undef I
#undef F

/* Walks the moby's group and sets the alert flag on every live enemy of class 3002 and the
   light-up flag on every live marker of class 3504. Does nothing if the moby has no group. */
void actor_alert_group_and_markers(Moby *moby)
{
    char *moby_base;
    u8 *id_cursor;
    u8 *id_list;

    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_group_l06_id_lists[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_base = g_moby_l06_table;
    for (;;) {
        Moby *other = moby_base + ((*(unsigned short *)id_cursor & 0x7FFF) << 8);

        if ((signed char)other->state >= 0) {
            if (other->oclass == 0xDB0 /* moby class 3504 */) {
                *(short *)((int)other->pvars + 0x316) = 1;
            }
        }
        if ((signed char)other->state >= 0) {
            if (other->oclass == 0xBBA /* moby class 3002 */) {
                *(int *)(other->pvars + 0x258) = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}

/* The id-list walks below read D_L06_001B281C as a bare symbol (a second name for the 4-byte
   `sda` pointer above, declared as a 12-byte array so the assembler keeps its loads absolute),
   while D_L06_001B2838 is a plain int: its `.extern` comes last in the file, which leaves a load
   in a branch delay slot on $gp and every other load on `lui`/`lw`. */
extern unsigned char *D_L06_001B281C_base[3] __asm__("D_L06_001B281C") __attribute__((sda));
extern int g_moby_l06_group_count;
extern int g_game_l06_frame_counter;

/* Overlays for an owner (L06Obj) and the state block it points to (L06Cfg); only the fields the
   next two functions touch are named. */
typedef struct {
    char pad0[0x220];
    float vec[4];
    char pad1[0x324 - 0x230];
    float scale;
    float angle;
    float blend;
    int stamp;
} L06Cfg;

typedef struct {
    char pad0[0x20];
    unsigned char kind;
    unsigned char group;
    char pad1[0x31 - 0x22];
    unsigned char live;
    char pad2[0x68 - 0x32];
    L06Cfg *cfg;
    char pad3[0x78 - 0x6C];
    int tint;
    char pad4[0xAA - 0x7C];
    short cls;
} L06Obj;

typedef struct {
    int a;
    int b;
} L06ColorPair;

extern void marker_draw_group(L06Obj *);
extern L06ColorPair g_marker_color_pairs[];
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(int, int, float);
extern void moby_transform_joint_point(void *moby, int joint, void *out);
extern void gfx_add_draw_callback_first(void *, void *);

/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   colour pair and, when its stamp is not the current one, refreshes every live class-0xDB0
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   func_L06_00444300 for the owner. */
void marker_update_pulse(L06Obj *self)
{
    L06Cfg *vars = self->cfg;
    L06ColorPair colors = g_marker_color_pairs[0];
    unsigned short *id_cursor;
    L06Obj *entity;
    L06Cfg *entity_vars;
    float angle;
    float blend;

    angle = FastAddRotations(vars->angle, 0.20943954f);
    vars->angle = angle;
    blend = FastSin(angle) * 0.5f + 0.5f;
    vars->blend = blend;
    self->tint = FastTweenColor(colors.a, colors.b, blend);
    if (vars->stamp != g_game_l06_frame_counter) {
        for (id_cursor = (unsigned short *)g_group_l06_id_lists[self->group];
             self->group != 0xFF && self->group <= g_moby_l06_group_count && id_cursor != 0 &&
             ((id_cursor != 0 && (short)id_cursor[-1] >= 0) || id_cursor == (unsigned short *)g_group_l06_id_lists[self->group]);
             id_cursor++) {
            entity = (L06Obj *)(D_L06_001B281C_base[0] + ((*id_cursor & 0x7FFF) << 8));
            if (entity == 0)
                break;
            if (entity->live != 0) {
                if (entity->cls == 0xDB0 /* moby class 3504 */) {
                    /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one */
                    if (entity->kind != 0xFE) {
                        if (entity->kind != 0xFD) {
                            entity_vars = entity->cfg;
                            moby_transform_joint_point(entity, 0, &entity_vars->vec);
                            entity_vars->stamp = g_game_l06_frame_counter;
                        }
                    }
                }
            }
        }
        gfx_add_draw_callback_first((void *)marker_draw_group, self);
    }
}

/* D_L06_001B10A0 is only used for its address, taken through $gp. D_L06_001B10B0 is one 8-byte
   object: its first word is loaded in a branch delay slot (so on $gp), its second as a bare
   symbol, which is how retail loads the two colours. */
extern int g_marker_corner_vec __attribute__((sda));
extern int g_marker_tween_colors[2];
extern void FastVecScale(void *out, void *in, float scale);
extern void transform_vector(void *a, void *b, void *c);
extern void gfx_l00_draw_billboard_quad(void *buf, int color, float f12, float f13);

/* Draws a pulsing billboard for each live class 0xDB0 moby in the group except kinds 0xFD and
   0xFE. */
void marker_draw_group(L06Obj *self)
{
    unsigned short *id_cursor;
    unsigned short *id_list;
    L06Obj *entity;
    L06Cfg *entity_vars;
    float corner[4];

    if (self->group == 0xFF)
        return;
    id_list = (unsigned short *)g_group_l06_id_lists[self->group];
    if (id_list == 0)
        return;
    for (id_cursor = id_list; self->group != 0xFF && self->group <= g_moby_l06_group_count && id_cursor != 0 &&
                ((id_cursor != 0 && (short)id_cursor[-1] >= 0) || id_cursor == (unsigned short *)g_group_l06_id_lists[self->group]);
         id_cursor++) {
        entity = (L06Obj *)(D_L06_001B281C_base[0] + ((*id_cursor & 0x7FFF) << 8));
        if (entity == 0)
            break;
        if (entity->live != 0) {
            if (entity->cls == 0xDB0 /* moby class 3504 */) {
                if (entity->kind != 0xFE) {
                    if (entity->kind != 0xFD) {
                        entity_vars = entity->cfg;
                        FastVecScale(corner, &g_marker_corner_vec, entity_vars->scale);
                        transform_vector(corner, corner, &entity_vars->vec);
                        gfx_l00_draw_billboard_quad(corner,
                                          FastTweenColor(g_marker_tween_colors[0], g_marker_tween_colors[1],
                                                        entity_vars->blend),
                                          entity_vars->scale * 0.2f, 0.08f);
                    }
                }
            }
        }
    }
}

/* The level's three turn angles, in degrees (37, 41 and 70); the step below turns them into
   radians per frame. The first one is read through $gp, the other two absolutely. */
extern float g_ring_spin_speed_x __attribute__((sda));
extern float g_ring_spin_speed_y;
extern float g_ring_spin_speed_z;

extern float func_32E5D0(float, float);
extern void func_32DE28(void *, void *);
extern void func_32DA88(void *, void *, void *);
extern void func_32D650(char *, char *, float);
extern void func_32D5C8(char *, char *, char *);
extern void moby_init_between_points(u8 *, void *, void *);

/* Turns the owner's three angles by the level's step, then walks the owner's eight records:
   each gets a fresh object, scaled and blended against the owner's own axes. `axes` is the
   scratch area func_32DE28 fills; its first vector is the one the objects are given. */
/* Spins a ring of eight objects around the owner by turning its three angles each frame. */
void object_ring_spin_update(Moby *moby)
{
    float axes[12];
    float v0[4];
    float v1[4];
    NotakObjectRingVars *vars = moby->pvars;
    char *point_ptr = (char *)vars + 0xA0;
    char *obj_ptr = (char *)vars + 0x80;
    char *center = moby->position;
    float step = 0.000290888245f;
    float one = 1.0f;
    float two = 2.0f;
    int i;

    *(float *)((char *)vars + 0x120) = func_32E5D0(vars->unk_120, g_ring_spin_speed_x * step);
    *(float *)((char *)vars + 0x124) = func_32E5D0(vars->unk_124, g_ring_spin_speed_y * step);
    vars->unk_128 = func_32E5D0(vars->unk_128, g_ring_spin_speed_z * step);
    func_32DE28(axes, &vars->unk_120);
    for (i = 7; i >= 0; i--) {
        func_32DA88(v0, point_ptr, axes);
        point_ptr += 0x10;
        func_32D650((char *)v0, (char *)v0, 3.0f);
        func_32D650((char *)v1, (char *)v0, 3.3333335f);
        func_32D5C8((char *)v0, (char *)v0, center);
        func_32D5C8((char *)v1, (char *)v1, center);
        v0[3] = one;
        v1[3] = two;
        moby_init_between_points(*(u8 **)obj_ptr, v0, v1);
        obj_ptr += 4;
    }
}

/* Sets up the path follower the first time, then handles its hits and keeps its turning in step. */
int follower_init_and_check_hits(Moby *moby)
{
    FollowerVars *vars = moby->pvars;
    int hit_result, old_mode;
    if (moby->state == 0) {
        if ((g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80) && vars->unk_33C) return 1;
        vars->unk_2AC = 0;
        moby->flags |= 0x800;
        vars->unk_254 = -1;
        vars->unk_A8 = 3;
        ((char *)vars)[0x70] = 7; ((char *)vars)[0x71] = 5; ((char *)vars)[0x72] = 6; ((char *)vars)[0x76] = 6; ((char *)vars)[0x77] = 6;
        vars->unk_7C = 0.10000000894f;
        vars->unk_80 = 0;
        vars->unk_84 = 0.00416666688398f;
        vars->unk_88 = 0.00833333376795f;
        vars->unk_8C = 0.00416666688398f;
        vars->unk_90 = 2.5f; vars->unk_94 = 0;
        vars->unk_9C = .4f;
        ((char *)vars)[0xCC] = 4; ((char *)vars)[0xCD] = 8; ((char *)vars)[0xCE] = 4; ((char *)vars)[0xCF] = 8;
        ((char *)vars)[0xD2] = 4; ((char *)vars)[0xD3] = 8; ((char *)vars)[0xD4] = 0; ((char *)vars)[0xD6] = 1;
        vars->unk_2A8 = vars->unk_34;
        ((char *)vars)[0x28] = 3;
        vars->unk_30 = 0; vars->unk_258 = 0; vars->unk_26C = 0;
        qzero((char *)vars + 0x230);
        qcopy(vars->unk_220, g_path_list[vars->unk_274] + 0x10);
        moby_set_state((char *)moby, 1, 0);
        if (moby->next_seq != 1) anim_start_blended((char *)moby, 1, 0, 0);
        moby->update_dist = 0x80; moby->draw_dist = 0x80;
        path_l01_compute_segment_lengths(g_path_list[vars->unk_274]);
        path_l01_compute_segment_lengths(g_path_list[vars->unk_270]);
        FastMemSet((char *)vars + 0x2B0, 0, 0x80);
    }
    vars->unk_258 = actor_choose_path_goal((char *)moby);
    moby->scale = moby->pclass->scale;
    old_mode = moby->behavior;
    hit_result = moby_apply_damage_to_object((char *)moby, (char *)vars + 0x60, 0);
    if (hit_result) {
        trigger_linked_object((char *)moby);
        if (hit_result < 4) PlayMobySound(2, 0, (char *)moby);
        if (old_mode == 1) vars->unk_24C = math_random_int_range(300, 360);
        if ((unsigned int)(hit_result - 4) < 2) moby_set_state((char *)moby, 8, -1);
    }
    if (vars->unk_98 & 3) moby->collision = 0;
    math_update_wrapped_angle_offset((char *)moby, (char *)vars + 0x280, (char *)vars + 0x284, .3f, .02327106148f, -1);
    moby_scale_owner_words_by_angles((char *)moby, (char *)vars + 0x288, (char *)vars + 0x28C, .1047197655f, .005235988647f, .006108653265982866f);
    return 0;
}

/* Runs a group of effect objects for the owner: sets them up, updates each step and hides them when the hero is too close. */
void effect_group_update(Moby *moby)
{
    NotakEffectGroupVars *vars;
    Context context;
    float position[4];
    int count, id, allowed;
    unsigned char *player = g_hero.ship_moby;
    if (player && *(short *)(player + 0xAA) == 0x45 /* moby class 69 */ && player[0x20] != 254 && player[0x20] != 253 && g_hero.state.current == HERO_STATE_RIDE) return;
    vars = moby->pvars;
    if (!vars) return;
    count = 1;
    if (vars->unk_18 != -1) count = g_effect_group_counts[vars->unk_18];
    count += vars->unk_10;
    context.kind = 48; context.count = count;
    context.a = &g_effect_context_a; context.b = &g_effect_context_b;
    context.items = g_effect_items; context.models = g_effect_models; context.data = g_effect_data;
    context.states = g_effect_group_counts; context.aux = g_effect_aux_buffer; context.more = g_effect_more_data;
    context.update = effect_pool_clear; context.callback = gfx_add_draw_callback_third;
    context.owner = moby;
    if (vars->unk_14 == 0 && vars->unk_18 != -1) {
        char *firstTarget = g_effect_target_records + vars->sound * 0x70;
        if (*(unsigned char **)(firstTarget + 0x88) != moby || *(unsigned char *)(firstTarget + 0x74) == 0)
            vars->sound = snd_start_in_slot(20, 4, (char *)moby);
    } else {
        id = vars->sound;
        if (id != -1) {
            char *secondTarget = g_effect_target_records + id * 0x70;
            if (*(unsigned char **)(secondTarget + 0x88) == moby && *(unsigned char *)(secondTarget + 0x74)) snd_stop_voice(id);
        }
        vars->sound = -1;
    }
    switch (moby->state) {
    case 0:
        water_init_object(&context);
        water_add_splash_entry((char *)moby, vars->unk_34);
        if (vars->cuboid_index != -1) {
            int alpha = 255;

            moby->update_dist = alpha;
        }
        /* fall through */
    case 1:
        water_update_controller(&context);
        break;
    case 2:
        water_advance_controller_state(&context);
        if (math_fabs(moby->position[2] - vars->unk_2C) <= 2 && vars->unk_18 != -1)
            math_step_value_toward_target(&moby->position[2], (char *)vars + 0x30, vars->unk_2C, .0016666667070239782f, .0016666667070239782f, .10000000894f);
        break;
    }
    water_update_ripple_patches(&context);
    if (vars->cuboid_index != -1 && !IsPointInCuboid(g_hero_l06_position, vars->cuboid_index)) {
        allowed = 1;
        if (*(int *)(g_hero_l06_position + 0x2C0)) {
            qcopy(position, g_hero_l06_position);
            position[2] = *(float *)vars;
            if (IsPointInCuboid((char *)position, vars->cuboid_index)) allowed = 0;
        }
        if (allowed) {
            for (id = vars->unk_10; id < context.count; ++id)
                *(short *)(context.items + id * 0x1190 + 0x1E) = 0;
        }
    }
}
