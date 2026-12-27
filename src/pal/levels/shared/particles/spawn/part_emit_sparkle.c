#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/spark_particle.h"
#include "pvars/visibomb_gun.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "structs/usage_stat.h"

extern int g_level_frame_count_l00 __attribute__((section(".sdata")));
/* part_emit_sparkle_pal, the PAL copy of part_emit_sparkle: the same C, where the kind, duration and size take the 50 Hz scale, 0.016666668f becomes 0.020000001f and 0.0011111111f becomes 0.0016000001f. */
void part_emit_sparkle_pal(Moby *actor) {
    char *state = actor->pvars;
    float offset[4], velocity[4], jitter[4];
    float *jitter_point, *velocity_point;
    int first_color, last_color, kind, duration, size, count;
    if (g_level_frame_count_l00 & 7) return;
    jitter_point = jitter;
    velocity_point = velocity;
    count = 0;
    do {
        count--;
        FastVecScale(offset, state, 0.5f);
        vec_random_direction(jitter_point, 0.0f, PAL_SPEED(PER_SEC(1)));
        FastVecAdd(offset, jitter_point, offset);
        vec_clear_128((VecQuad *)velocity_point);
        offset[3] = math_random_float_range(0.25f, 0.15f);
        velocity[3] = math_random_float_range(0.15f, 0.05f);
        first_color = FastTweenColor(0x804080FF, 0x8040FFFF, math_random_float_range(0.0f, 1.0f));
        last_color = FastTweenColor(0x80104040, 0x80002080, math_random_float_range(0.0f, 1.0f));
        kind = FloatToInt(((math_random_float_range(0.0f, 1.0f) + 1.0f) * 5.0f + 2.0f) * 0.16666667f);
        duration = FloatToInt(((math_random_float_range(-0.5f, 0.5f) + 1.0f) * 150.0f + 2.0f) * 0.16666667f);
        size = FloatToInt(((math_random_float_range(-0.5f, 0.5f) + 1.0f) * 50.0f + 2.0f) * 0.16666667f);
        gravity_offset_position(actor->position, velocity_point, velocity_point, (float)duration * PAL_ACCEL(PER_SEC_SQ(4)));
        part_spawn_trail(actor->position, offset, velocity_point, first_color, last_color, kind, duration, size, 0x10019);
    } while (count >= 0);
}

extern int F6eb4f363_FUN_002A77E0(int mode);
extern float F6eb4f363_FUN_002A90F8(char *object, char *local);
extern void F6eb4f363_FUN_00282D30(char *local, int value, float scale);
extern float F6eb4f363_FUN_002A7878(float low, float high);
extern void *F6eb4f363_FUN_002BF728(char *object, char *local, float amount, float base);

/* Sometimes spawns a small puff of bubbles on the ground under the object. */
void part_spawn_random_bubble_pal(Moby *object)
{
    char local[16];
    float base;
    int value = (int)object->pvars;

    if (F6eb4f363_FUN_002A77E0(4))
        return;
    base = F6eb4f363_FUN_002A90F8(object->position, local);
    F6eb4f363_FUN_00282D30(local, value, 0.25f);
    F6eb4f363_FUN_002BF728(object->position, local, F6eb4f363_FUN_002A7878(0.05f, 0.1f) * 210000.0f, base);
}

typedef struct {
    u8 pad00[0x23];
    u8 field23;
    u8 pad24[8];
    f32 field2C;
} NativeUpdate775View;
typedef struct { int color[4]; } ParticleUpdateColors;
extern ParticleUpdateColors g_spark_particle_colors;

/* Per-frame update of a drifting spark particle: sheds colored sparks, slows down, and removes itself when it fades or leaves the map (PAL). */
void spark_particle_update_pal(Moby *object)
{
    ParticleUpdateColors colors;
    Vec4 direction, random;
    SparkParticleVars *state = object->pvars;
    int enabled = 1;
    if (state->mode != 0)
        if (math_random_int_below(2))
            enabled = 0;
    if ((object->command & 1) && enabled) {
        int color;
        colors = g_spark_particle_colors;
        random.q = 0;
        random.f[0] = math_random_float_range(-1.0f, 1.0f);
        random.f[1] = math_random_float_range(-1.0f, 1.0f);
        random.f[2] = math_random_float_range(-1.0f, 1.0f);
        direction.q = (VecQuad)random.q;
        vec_scale_to_length(&direction, &direction, 0.020000001f);
        if (object->command & 0xFE) {
            color = gfx_swap_packed_color_channels(colors.color[math_random_int_below(4)],
                                object->command >> 1);
            part_spawn_scaling(object->position, &direction, color,
                         gfx_swap_packed_color_channels(0x4FFF, object->command >> 1),
                         37, 50, 120, 1);
        } else {
            part_spawn_scaling(object->position, &direction, colors.color[math_random_int_below(4)],
                         0x4FFF, 37, 50, 120, 1);
        }
    }
    object->rot[0] = FastAddRotations(object->rot[0], state->spin[0]);
    object->rot[1] = FastAddRotations(object->rot[1], state->spin[1]);
    FastVecAdd(object->position, object->position, state);
    moby_mix_on_inner_data(object, state, state, 0.00584f);
    if (object->position[0] < 0.0f || object->position[1] < 0.0f ||
        object->position[2] < 0.0f) {
        DeleteMoby((NativeUpdate775View *)object);
        return;
    }
    if (state->timer < state->unk_1A / 4) {
        float amount = IntToFloat(state->timer);
        object->scale = state->scale * amount /
                                  IntToFloat(state->unk_1A / 4);
    }
    if (FastDecTimer((short *)&state->timer))
        DeleteMoby((NativeUpdate775View *)object);
}

/* visibomb_gun_update_pal, the PAL copy of visibomb_gun_update: the same C, where 40, 23 and 60 become 33, 19 and 50, and the time stat takes the 50 Hz scale at each read. */
extern UsageStat g_statistics_table[];
extern int g_current_game_mode_l00[] __attribute__((sda)), g_requested_game_mode_l00[] __attribute__((sda));
extern unsigned int g_frame_counter __attribute__((section(".sdata")));
extern unsigned int g_current_map_index[] __attribute__((sda));
extern CameraSystem g_camera_l00;
extern void anim_start_blended_pal(void *, int, int, int), level_start_timed_object_once_pal(void);
extern char *visibomb_create_missile_pal(char *, char *, float, float);
/* Starts the tether when the shared input and movement gates permit it. */
void visibomb_gun_update_pal(Moby *actor) {
    VisibombGunVars *state;
    int ready;
    float point[4];
    float heading, pitch;
    if (!actor) return;
    state = actor->pvars;
    ready = 1;
    fast_dec_word_timer(state);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) ready = 0; }
    else g_hero.weapon_cooldown = 33;
    if (g_current_game_mode_l00[0] || g_requested_game_mode_l00[0] != -2 || !(g_pad_state.pressed & g_hero.items[0].button_mask) || state->fire_delay || state->missile || g_hero.item_use_locked) goto finish;
    if (g_hero.state.control_mode == HERO_MODE_HURT || g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_LEDGE || g_hero.state.control_mode == HERO_MODE_JUMP || g_hero.state.control_mode == HERO_MODE_GLIDE || g_hero.state.control_mode == HERO_MODE_ATTACK || g_hero.state.control_mode == HERO_MODE_SLIDE || g_hero.state.control_mode == HERO_MODE_GRAPPLE_SWING || g_hero.state.control_mode == HERO_MODE_NO_CONTROL || g_hero.state.control_mode == HERO_MODE_PUSHBACK || g_hero.state.control_mode == HERO_MODE_THRUSTER_SLAM || g_hero.state.control_mode >= 13 || g_hero.state.current == HERO_STATE_STAND_STILL || g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE) goto finish;
    if (((char *)g_camera_l00.current && *(short *)((char *)g_camera_l00.current + 0x86) == 5) || !g_hero.grounded_frames || g_hero.items[0].ready_frames < 19) goto finish;
    if (g_hero.ground_moby && (g_hero.ground_moby->oclass == MOBY_CLASS_TELEPORTER_3 || g_hero.ground_moby->oclass == MOBY_CLASS_TELEPORTER) && ready) goto finish;
    if (weapon_spend_ammo(-1, 1)) {
        pitch = 0.0f;
        heading = g_hero.held_pose_rot[2];
        if (g_hero.item_near_wall == 1 || g_hero.item_mode) {
            pitch = fast_arc_tan(vec_length_xy(actor->rot_rows[1]), actor->rot_rows[1][2]);
            vec_build_spherical_offset(point, 0.6f, heading, -pitch);
            FastVecAdd(point, point, actor->position);
        } else {
            vec_build_spherical_offset(point, 0.6f, heading, -pitch);
            FastVecAdd(point, point, actor->position);
        }
        if (actor->next_seq != 3) anim_start_blended_pal(actor, 3, 0, 0);
        level_start_timed_object_once_pal();
        *(char **)&state->missile = visibomb_create_missile_pal(actor, (char *)point, heading, pitch);
        if (g_statistics_table[14].count < 0xFFFF) g_statistics_table[14].count++;
        if (g_statistics_table[14].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[14].last_time = PAL_FRAMES(g_frame_counter);
        g_statistics_table[14].level_mask |= 1 << g_current_map_index[0];
        g_statistics_table[14].level_mask |= 0x80000000;
        state->fire_delay = 50;
        goto finish;
    }
    if (g_pad_state.pressed & g_hero.items[0].button_mask) PlayMobySound(0, 0, actor);
finish:
    if ((actor->anim_flags & MOBY_ANIM_ENDED) && actor->next_seq != 1) anim_start_blended_pal(actor, 1, 0, 0);
    actor->flags |= MOBY_NO_BOUNDS;
}
