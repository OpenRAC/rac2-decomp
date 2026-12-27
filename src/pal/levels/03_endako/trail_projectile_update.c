#include "common.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TrailL03L03ProjectileUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ s32 timer;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
} TrailL03L03ProjectileUpdateVars;

extern float g_trail_projectile_trace_length __attribute__((sda));
extern Vec4 g_zero_vector_l03 __attribute__((sda));
extern CollisionHit g_collision_hit_l03;
extern void part_spawn_spark_burst_3_l00_pal(void *, int, int);

/* Advances the trail, resolves a collision, then settles and fades the object. */
void trail_l03_projectile_update_l03_pal(Moby *moby)
{
    float next_position[4], trace_end[4], matrix[12], particle_position[4], trail_position[4], trail_step[4];
    int i, color;

    TrailL03L03ProjectileUpdateVars *state = moby->pvars;
    switch (moby->state) {
    case 0: {
        float size;
        FastVecAdd(next_position, moby->position, state);
        vec_scale_to_length(trace_end, moby->rot_rows, g_trail_projectile_trace_length);
        FastVecAdd(trace_end, trace_end, next_position);
        make_hit_descriptor(matrix, moby, 1, &g_zero_vector_l03, (float)state->unk_38);
        vec_copy((trail_position), moby->position);
        FastVecScale(trail_step, state, -0.2f);
        i = 4;
        do {
            i--;
            size = math_random_float_range(0.1f, 0.3f);
            color = math_random_int_below(255);
            vec_random_direction(particle_position, 0.0f, 0.1f);
            FastVecAdd(particle_position, particle_position, trail_position);
            part_spawn_gravity_fade(particle_position, &g_zero_vector_l03, 12, 0x808080, color, 32, 0, size*210000.0f, size*42000.0f, 0.0f, 0);
            FastVecAdd(trail_position, trail_position, trail_step);
        } while (i >= 0);
        if (CollLine(next_position, trace_end, 0, moby, matrix) && g_collision_hit_l03.surface > 0) {
            vec_copy((char *)state + 0x20, g_collision_hit_l03.point.f);
            vec_copy(state->unk_10, g_collision_hit_l03.normal.f);
            state->unk_34 = g_trail_projectile_trace_length;
            part_spawn_spark_burst_3_l00_pal(g_collision_hit_l03.point.f, 10, 1);
            moby_set_state(moby, 1, -1);
        }
        vec_copy(moby->position, (next_position));
        if (fast_dec_word_timer(&state->timer)) DeleteMoby(moby);
        break;
    }
    case 1: {
        void *rotation = &moby->rot[1];
        float step;
        step = fast_arc_tan(vec_length_xy(state->unk_10), state->unk_10[2]);
        StepAngleTowardTarget(rotation, 0, step, 0.12566373f);
        vec_copy(moby->position, (char *)state + 0x20);
        vec_scale_to_length(next_position, moby->rot_rows, -state->unk_34);
        FastVecAdd(moby->position, moby->position, next_position);
        ApproachValue(&state->unk_34, 0.0f, 0.0060000005f);
        { float amount = state->unk_34;
          step = amount*1.2566373f;
          moby->rot[0] = FastAddRotations(moby->rot[0], step); }
        if (state->unk_34 <= 0.0f) {
            moby_set_state(moby, 2, -1);
            state->timer = 50;
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&state->timer)) goto finish;
        break;
    }
    return;
finish:
    if (moby->alpha < 4) DeleteMoby(moby);
    else moby->alpha-=4;
}
