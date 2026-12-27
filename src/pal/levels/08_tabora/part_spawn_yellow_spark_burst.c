#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* part_spawn_yellow_spark_burst_pal, the PAL copy of part_spawn_yellow_spark_burst: the same C at 50 Hz, where 0.016666668f
   becomes 0.020000001f, 0.16666667f becomes 0.2f, 0.008333334f becomes 0.010000001f, 10 and 30 go
   through the 50 Hz scale and the math_random_float_range(15.0f, 75.0f) value goes through its float form.

   Retail hoists 5.0f out of the inner loop but not 2.0f, 0.16666667f or -1. The inner body's w, v and
   u leave in the first loop pass, in retail's order, so 5.0f goes first in the second pass, and
   col1's initial value holds that pass at 59 real insns, which keeps 2.0f in the loop. */


/* Shoots out a burst of 200 yellow sparks from the object that inherit its movement (PAL: 50 Hz timings). */
void part_spawn_yellow_spark_burst_pal(char *moby, char *base_velocity) {
    float position[4];
    float velocity[4];
    float acceleration[4];
    int burst;
    int spark;
    float direction;
    float speed;
    float upSpeed;
    char *src = moby + 0x10;

    for (burst = 0; burst < 20; burst++) {
        vec_copy(position, src);
        vec_add_random_offset(position, 0.25f);
        position[2] += 0.25f;
        direction = math_random_angle();
        speed = math_random_float_range(1.0f, 8.0f);
        upSpeed = math_random_float_range(2.0f, 6.0f);
        FastVecScale(velocity, base_velocity, math_random_float_range(0.0f, 0.0f) * PAL_SPEED(PER_SEC(1)));
        velocity[0] += FastCos(direction) * PAL_SPEED(PER_SEC(1)) * speed;
        velocity[1] += FastSin(direction) * PAL_SPEED(PER_SEC(1)) * speed;
        velocity[2] += upSpeed * PAL_SPEED(PER_SEC(1));
        vec_copy(acceleration, velocity);
        acceleration[2] -= 0.2f;
        for (spark = 0; spark < 10; spark++) {
            float w = 0.125f;
            float v = 1.0f;
            float u = 0.065f;
            float k = math_random_float_range(0.5f, 1.5f);
            int col1 = 0;
            int col2;

            velocity[3] = k * w;
            acceleration[3] = k * u;
            vec_add_random_offset(position, w);
            vec_add_random_offset(acceleration, PAL_SPEED(PER_SEC_SQ(30)));
            col1 = FastTweenColor(0x8000EEEE, 0x8000FF90, math_random_float_range(0.0f, v));
            col2 = FastTweenColor(0xFFEE, 0xFFEE, math_random_float_range(0.0f, v));
            part_spawn_trail(position, velocity, acceleration, col1, col2, PAL_FRAMES(10), PAL_FRAMES(30), FloatToInt((math_random_float_range(15.0f, 75.0f) * 5.0f + 2.0f) * PER_SEC(10)), -1);
        }
    }
}
