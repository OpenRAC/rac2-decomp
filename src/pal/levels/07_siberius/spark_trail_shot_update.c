#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/collision.h"

extern void *part_spawn_cloud_pal(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void UpdateCollisionRing_pal(u8 *);
extern CollisionHit g_collision_hit_l07;
extern f32 g_trail_axis_turn_rate __attribute__((sda)), g_trail_growth_rate __attribute__((sda));
extern f32 g_trail_growth_limit __attribute__((sda)), g_trail_fade_rate __attribute__((sda));
extern f32 g_trail_jitter_step __attribute__((sda));
extern s32 g_trail_particle_count __attribute__((sda));
extern u32 g_trail_particle_color __attribute__((sda));
extern s32 g_trail_size_range[] MACRO_ADDR;
extern s32 g_trail_size_range_gp SDATA(D_L07_001B0E70);
extern f32 g_trail_life_range[] MACRO_ADDR;
extern f32 g_trail_life_range_gp SDATA(D_L07_001B0E78);

/* The state block at object + 0x68; only the fields this function touches are named. */
typedef struct {
    f32 position[4];
    f32 direction[4];
    u8 *attachment;
    f32 growth, strength, phase, phase_step;
} SiberiusTrailState;

/* Updates a spark trail shot: it flies along its direction under gravity leaving particles, and on
   hitting something it turns into a growing, fading burst that is then removed (PAL: 50 Hz timings). */
void spark_trail_shot_update_pal(Moby *object)
{
    Vec4 axis, up, direction;
    f32 rotation[12];
    Vec4 previous, displacement, origin, point, velocity, speed;
    f32 magnitude, life, step;
    SiberiusTrailState *trail = object->pvars;
    s32 i, size, count;
    u32 color;
    switch (object->state) {
    case 0:
        set_vector_unit_z(&up);
        if (trail->attachment) matrix_mul_vec3(&direction, trail->direction, trail->attachment + 0xC0);
        else qcopy(&direction, trail->direction);
        FastVecCross(&axis, &up, &direction);
        vec_set_direction_with_complement(&axis, &axis, g_trail_axis_turn_rate * PAL_SPEED(DEG_PER_SEC(1)));
        quaternion_to_rotation_basis(&axis, rotation);
        multiply_matrix3x3(object->rot_rows, rotation, object->rot_rows);
        qcopy(&previous, object->position);
        trail->direction[2] -= trail->direction[3];
        if (trail->attachment) {
            FastVecAdd(trail->position, trail->position, trail->direction);
            matrix_mul_vec3(object->position, trail->position, trail->attachment + 0xC0);
            FastVecAdd(object->position, object->position, trail->attachment + 0x10);
            matrix_mul_vec3(&displacement, trail->direction, trail->attachment + 0xC0);
            FastVecSub(&origin, object->position, &displacement);
        } else {
            FastVecAdd(object->position, object->position, trail->direction);
            qcopy(&displacement, trail->direction);
            qcopy(&origin, &previous);
        }
        magnitude = FastVecLength(&displacement);
        for (i = 0; i < g_trail_particle_count; i++) {
            size = PAL_FRAMES(math_random_int_range(g_trail_size_range_gp, g_trail_size_range[1]));
            count = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
            life = math_random_float_range(g_trail_life_range_gp, g_trail_life_range[1]) * 210000.0f;
            speed.f[0] = magnitude;
            ApproachValue(speed.f, 0.0f, math_random_float_range(2.0f, 6.0f) * 0.020000001f);
            vec_scale_to_length(&velocity, &displacement, speed.f[0]);
            lerp_vector(&point, object->position, &origin, math_random_float_range(0.0f, 1.0f));
            color = g_trail_particle_color;
            part_spawn_cloud_pal(&point, &velocity, size, (s32)color >> 24, color & 0xFFFFFF, count,
                         life, 500.0f, 1.0f, 0.0f, 1.0f);
        }
        if (CollLine(&previous, object->position, 2, object, 0)) {
            qcopy(object->position, g_collision_hit_l07.point.i);
            moby_set_state(object, 1, -1);
        } else {
            unsigned int timer = object->state_time;
            unsigned int old = timer++;
            object->state_time = timer;
            if (old >= 251) DeleteMoby((int)object);
        }
        break;
    case 1:
        if (flag_set_first_pending(object)) {
            snd_play_from_class_bank(4, 0, object, 0xE5F);
            object->collision = 0;
            object->flags = (object->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            object->position[2] += 0.333f;
            trail->growth = 0.1f;
            trail->strength = 1.0f;
            if (math_random_int_below(2)) step = -g_trail_jitter_step * 0.020000001f;
            else step = g_trail_jitter_step * 0.020000001f;
            trail->phase_step = step;
            trail->phase = math_random_float_range(0.0f, 1.0f);
        }
        if (trail->attachment)
            moby_transform_point_and_rotation_by_parent(object, trail->attachment, object->position, object->rot, object->position, object->rot);
        trail->growth += g_trail_growth_rate * 0.020000001f;
        if (trail->growth >= g_trail_growth_limit) {
            ApproachValue(&trail->strength, 0.0f, g_trail_fade_rate * 0.020000001f);
            if (trail->strength <= 0.0f) { DeleteMoby((int)object); return; }
        }
        trail->phase += trail->phase_step;
        if (trail->phase > 1.0f) trail->phase -= 1.0f;
        else if (trail->phase < 0.0f) trail->phase += 1.0f;
        gfx_add_draw_callback_first(UpdateCollisionRing_pal, object);
        break;
    }
}
