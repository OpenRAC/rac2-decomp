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
void ribbon_init_emitters_pal(Moby *moby)
{
    BannerVars *vars = moby->pvars;
    f32 offset[4] __attribute__((aligned(16)));
    s32 i;

    for (i = 0; i < 2; i++) {
        u8 *emitter = (u8 *)vars + i * 0xA0;

        vec_random_direction(emitter + 0x60, g_ribbon_emitter_angle_a_deg * PAL_SPEED(DEG_PER_SEC(1)), g_ribbon_emitter_angle_b_deg * PAL_SPEED(DEG_PER_SEC(1)));
        vec_random_direction(emitter + 0x70, g_ribbon_emitter_angle_a_deg * PAL_SPEED(DEG_PER_SEC(1)), g_ribbon_emitter_angle_b_deg * PAL_SPEED(DEG_PER_SEC(1)));
        vec_random_direction(emitter + 0x80, g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        vec_random_direction(emitter + 0x90, g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        qcopy(vars, vars->position);
        qcopy(vars->unk_0A0, vars->position);
        matrix_mul_vec3(offset, g_emitter_offset_vectors + math_random_int_below(6) * 16, moby->rot_rows);
        FastVecAdd(offset, moby->position, offset);
        qcopy(vars->points, offset);
    }
}
