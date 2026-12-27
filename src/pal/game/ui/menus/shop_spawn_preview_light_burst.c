#include "common.h"
#include "vector_math.h"
#include "game/particles.h"

/* shop_spawn_preview_light_burst_pal, the PAL copy of shop_spawn_preview_light_burst: the same C, where the count
   math_random_int_range returns is scaled to 50 Hz before it is passed on.  The
   divisor sits in a local set before the loop's counter, which keeps the
   counter in $s3 and the divisor in $s4. */

extern float g_preview_burst_ribbon_value_a __attribute__((sda));

extern float g_preview_burst_ribbon_value_b __attribute__((sda));

extern float g_preview_burst_ribbon_value_c __attribute__((sda));

extern float g_preview_burst_ribbon_value_d __attribute__((sda));

extern float g_light_burst_direction[];

void shop_spawn_preview_light_burst_pal(void *unused_object)
{
    f32 offset[4], start[4], end[4], end_base[4];
    f32 *direction = g_light_burst_direction;
    f32 *origin = direction - 140;
    s32 i;
    s32 ret;
    s32 scale = 6;

    i = 5;
    do {
        FastVecScale(offset, direction, 9.0f);
        FastVecAdd(start, origin, offset);
        vec_random_direction(end, 0.1f, 3.0f);
        FastVecScale(offset, direction, 3.0f);
        FastVecAdd(end_base, origin, offset);
        FastVecAdd(end, end_base, end);
        ret = ((s32)math_random_int_range(8, 12) * 5 + 2) / scale;
        part_spawn_ribbon_effect_moby(start, end, ret, 0x00808080, 0x00808080, 0x00FF1010, 0x00FF1010,
                            0x00FF1010, g_preview_burst_ribbon_value_a, g_preview_burst_ribbon_value_b,
                            g_preview_burst_ribbon_value_c, g_preview_burst_ribbon_value_d);
        i--;
    } while (i >= 0);
}
