#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* part_throw_spark_fan_pal, the PAL copy of part_throw_spark_fan: the same C, where each count runs through
   the 50 Hz scale PAL_FRAMES(x) and gravity becomes 0.0036000002f. A unit of its own for the template's
   opt-in quadword-copy profile and scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier,
   config/cflags.txt). */


extern int g_spark_fan_colors_a[2] __attribute__((sda));
extern int g_spark_fan_colors_b[2] __attribute__((sda));

/* Throws a fan of thirty sparks from above the moby. (PAL: frame counts scaled to 50 Hz) */
void part_throw_spark_fan_pal(Moby *moby, float lo, float hi) {
    float offset[4];
    float origin[4];
    float upSpread[4];
    float sideSpread[4];
    float velocity[4];
    float pull[4];
    float sparkPos[4];
    int i;
    float scale;
    int partA, partB, partC;
    int colorA, colorB;
    float gravity = PAL_ACCEL(0.0025f);

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 4.0f;
    offset[3] = 1.0f;
    FastVecAdd(origin, offset, moby->position);
    i = 29;
    do {
        vec_scale_to_length(sideSpread, moby->rot_rows[0], math_random_float_range(-0.8f, 0.8f));
        vec_scale_to_length(upSpread, moby->rot_rows[2], math_random_float_range(0.25f, 1.0f));
        FastVecAdd(velocity, moby->rot_rows[1], sideSpread);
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
        colorA = FastTweenColor(g_spark_fan_colors_a[0], g_spark_fan_colors_a[1], math_random_float_range(0.0f, 1.0f));
        colorB = FastTweenColor(g_spark_fan_colors_b[0], g_spark_fan_colors_b[1], math_random_float_range(0.0f, 1.0f));
        vec_copy(sparkPos, origin);
        vec_add_random_offset(sparkPos, 0.25f);
        part_spawn_trail(sparkPos, velocity, pull, colorA, colorB, partA, partB, partC, 0x1003C);
    } while (--i >= 0);
}
