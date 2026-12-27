#include "common.h"
#include "pal_units.h"
#include "pvars/banner.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern unsigned char g_emitter_offset_vectors[];
extern f32 g_ribbon_emitter_angle_a_deg __attribute__((sda));
extern f32 g_ribbon_emitter_angle_b_deg __attribute__((sda));
extern f32 g_ribbon_emitter_spread_a __attribute__((sda));
extern f32 g_ribbon_emitter_spread_b __attribute__((sda));

/* Gives each of the two ribbon emitters random directions and a random start offset around the object (PAL). */
void ribbon_init_emitters_pal(Moby *obj)
{
    BannerVars *state = obj->pvars;
    f32 point[4] __attribute__((aligned(16)));
    s32 i;

    for (i = 0; i < 2; i++) {
        WobbleCurve *ribbon = &state->ribbons[i];

        vec_random_direction(ribbon->bend_turn[0], g_ribbon_emitter_angle_a_deg * PAL_SPEED(DEG_PER_SEC(1)), g_ribbon_emitter_angle_b_deg * PAL_SPEED(DEG_PER_SEC(1)));
        vec_random_direction(ribbon->bend_turn[1], g_ribbon_emitter_angle_a_deg * PAL_SPEED(DEG_PER_SEC(1)), g_ribbon_emitter_angle_b_deg * PAL_SPEED(DEG_PER_SEC(1)));
        vec_random_direction(ribbon->bend_size[0], g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        vec_random_direction(ribbon->bend_size[1], g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        qcopy(state->ribbons[0].start, state->position);
        qcopy(state->ribbons[1].start, state->position);
        matrix_mul_vec3(point, g_emitter_offset_vectors + math_random_int_below(6) * 16, obj->rot_rows);
        FastVecAdd(point, obj->position, point);
        qcopy(state->ribbons[0].end, point);
    }
}
