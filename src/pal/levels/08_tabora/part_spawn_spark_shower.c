#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* part_spawn_spark_shower_l08_pal, the PAL copy of part_spawn_spark_shower_l08: the same C at 50 Hz, where 0.016666668f
   becomes 0.020000001f, 0.16666667f becomes 0.2f, 0.008333334f becomes 0.010000001f, 10 and 30 go
   through the 50 Hz scale and the math_random_float_range(5.0f, 25.0f) value goes through its float form.

   Retail hoists 2.0f and 0.16666667f out of the inner loop last, in the second loop pass. With 0.065f
   left as a literal that pass sees 58 real insns and a threshold of about 61, less 3 per hoist, so
   0.16666667f, the third hoist, stays in the loop. w, v, m and u leave in the first pass, in retail's
   order, so 0.065f is no longer a second-pass hoist. */


/* Shoots a shower of small yellow sparks out of a point, moving along with the given speed (PAL: 50 Hz timings). */
void part_spawn_spark_shower_l08_pal(char *moby, char *base_velocity) {
    float position[4];
    float velocity[4];
    float accel[4];
    int burst;
    int i;
    float angle;
    float radius;
    float rise;
    int col1;
    int col2;
    char *src = moby + 0x10;

    for (burst = 0; burst < 20; burst++) {
        vec_copy(position, src);
        vec_add_random_offset(position, 0.25f);
        position[2] += 0.25f;
        angle = math_random_angle();
        radius = math_random_float_range(1.0f, 8.0f);
        rise = math_random_float_range(2.0f, 6.0f);
        FastVecScale(velocity, base_velocity, math_random_float_range(0.0f, 0.0f) * PAL_SPEED(PER_SEC(1)));
        velocity[0] += FastCos(angle) * PAL_SPEED(PER_SEC(1)) * radius;
        velocity[1] += FastSin(angle) * PAL_SPEED(PER_SEC(1)) * radius;
        velocity[2] += rise * PAL_SPEED(PER_SEC(1));
        vec_copy(accel, velocity);
        accel[2] -= 0.2f;
        for (i = 0; i < 10; i++) {
            float w = 0.125f;
            float v = 1.0f;
            float m = 5.0f;
            float u = 0.065f;
            float k = math_random_float_range(0.5f, 1.5f);

            velocity[3] = k * w;
            accel[3] = k * u;
            vec_add_random_offset(position, w);
            vec_add_random_offset(accel, PAL_SPEED(PER_SEC_SQ(30)));
            col1 = FastTweenColor(0x8000EEEE, 0x8000FF90, math_random_float_range(0.0f, v));
            col2 = FastTweenColor(0xFFEE, 0xFFEE, math_random_float_range(0.0f, v));
            part_spawn_trail(position, velocity, accel, col1, col2, PAL_FRAMES(10), PAL_FRAMES(30), FloatToInt((math_random_float_range(m, 25.0f) * m + 2.0f) * PER_SEC(10)), -1);
        }
    }
}
