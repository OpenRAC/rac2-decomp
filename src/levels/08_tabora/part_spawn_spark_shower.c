#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"


/* Shoots a shower of small yellow sparks out of a point, moving along with the given speed. */
void part_spawn_spark_shower_l08(Moby *moby, char *baseVelocity) {
    float position[4];
    float velocity[4];
    float accel[4];
    int burst;
    int i;
    float angle;
    float radius;
    float rise;
    int startColor;
    int endColor;
    char *src = moby->position;

    for (burst = 0; burst < 20; burst++) {
        vec_copy(position, src);
        vec_add_random_offset(position, 0.25f);
        position[2] += 0.25f;
        angle = math_random_angle();
        radius = math_random_float_range(1.0f, 8.0f);
        rise = math_random_float_range(2.0f, 6.0f);
        FastVecScale(velocity, baseVelocity, math_random_float_range(0.0f, 0.0f) * PER_SEC(1));
        velocity[0] += FastCos(angle) * PER_SEC(1) * radius;
        velocity[1] += FastSin(angle) * PER_SEC(1) * radius;
        velocity[2] += rise * PER_SEC(1);
        vec_copy(accel, velocity);
        accel[2] -= PER_SEC(10);
        for (i = 0; i < 10; i++) {
            float k = math_random_float_range(0.5f, 1.5f);

            velocity[3] = k * 0.125f;
            accel[3] = k * 0.065f;
            vec_add_random_offset(position, 0.125f);
            vec_add_random_offset(accel, PER_SEC_SQ(30));
            startColor = FastTweenColor(0x8000EEEE, 0x8000FF90, math_random_float_range(0.0f, 1.0f));
            endColor = FastTweenColor(0xFFEE, 0xFFEE, math_random_float_range(0.0f, 1.0f));
            part_spawn_trail(position, velocity, accel, startColor, endColor, 10, 30, FloatToInt(math_random_float_range(5.0f, 25.0f)), -1);
        }
    }
}
