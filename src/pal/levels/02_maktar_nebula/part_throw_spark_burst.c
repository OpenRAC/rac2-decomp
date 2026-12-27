#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

extern int g_spark_burst_colors_a[2] __attribute__((sda));
extern int g_spark_burst_colors_b[2] __attribute__((sda));

/* part_throw_spark_burst_pal, the PAL copy of part_throw_spark_burst: the same C, where the three frame counts are
   scaled to 50 Hz and the downward pull per frame becomes 0.002f. */
/* Throws a burst of twenty sparks from the back of the moby. (PAL: frame counts scaled to 50 Hz) */
void part_throw_spark_burst_pal(Moby *moby, float lo, float hi) {
    float offset[4];
    float origin[4];
    float upSpread[4];
    float sideSpread[4];
    float velocity[4];
    float pull[4];
    int i;
    float scale;
    int partA, partB, partC;
    int colorA, colorB;
    float gravity = 0.002f;

    FastVecScale(offset, moby->rot_rows[2], 1.75f);
    FastVecAdd(origin, offset, moby->position);
    FastVecScale(offset, moby->rot_rows[0], -0.5f);
    FastVecAdd(origin, offset, origin);
    i = 19;
    do {
        vec_scale_to_length(sideSpread, moby->rot_rows[1], math_random_float_range(-1.0f, 1.0f));
        vec_scale_to_length(upSpread, moby->rot_rows[2], math_random_float_range(-0.15f, 1.0f));
        FastVecAdd(velocity, moby->rot_rows[0], sideSpread);
        FastVecAdd(velocity, velocity, upSpread);
        vec_scale_to_length(velocity, velocity, math_random_float_range(lo, hi));
        scale = math_random_float_range(0.5f, 1.5f);
        partA = FloatToInt((scale * 50.0f + 2.0f) * 0.16666667f);
        partB = FloatToInt((scale * 150.0f + 2.0f) * 0.16666667f);
        partC = FloatToInt((scale * 35.0f + 2.0f) * 0.16666667f);
        velocity[3] = math_random_float_range(0.2f, 0.6f);
        vec_clear_128(pull);
        pull[2] = -gravity * (float)(partA + partB + partC);
        FastVecAdd(pull, pull, velocity);
        pull[3] = 0.01f;
        colorA = FastTweenColor(g_spark_burst_colors_a[0], g_spark_burst_colors_a[1], math_random_float_range(0.0f, 1.0f));
        colorB = FastTweenColor(g_spark_burst_colors_b[0], g_spark_burst_colors_b[1], math_random_float_range(0.0f, 1.0f));
        part_spawn_trail(origin, velocity, pull, colorA, colorB, partA, partB, partC, 0x1003C);
    } while (--i >= 0);
}
