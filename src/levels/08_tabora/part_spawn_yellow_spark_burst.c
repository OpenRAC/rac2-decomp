#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"


/* Shoots out a burst of 200 yellow sparks from the object that inherit its movement. */
void part_spawn_yellow_spark_burst(Moby *moby, char *baseVelocity) {
    float position[4];
    float velocity[4];
    float acceleration[4];
    int burst;
    int spark;
    float direction;
    float speed;
    float upSpeed;
    int colorStart;
    int colorEnd;
    char *mobyPos = moby->position;

    for (burst = 0; burst < 20; burst++) {
        vec_copy(position, mobyPos);
        vec_add_random_offset(position, 0.25f);
        position[2] += 0.25f;
        direction = math_random_angle();
        speed = math_random_float_range(1.0f, 8.0f);
        upSpeed = math_random_float_range(2.0f, 6.0f);
        FastVecScale(velocity, baseVelocity, math_random_float_range(0.0f, 0.0f) * PER_SEC(1));
        velocity[0] += FastCos(direction) * PER_SEC(1) * speed;
        velocity[1] += FastSin(direction) * PER_SEC(1) * speed;
        velocity[2] += upSpeed * PER_SEC(1);
        vec_copy(acceleration, velocity);
        acceleration[2] -= PER_SEC(10);
        for (spark = 0; spark < 10; spark++) {
            float sizeScale = math_random_float_range(0.5f, 1.5f);

            velocity[3] = sizeScale * 0.125f;
            acceleration[3] = sizeScale * 0.065f;
            vec_add_random_offset(position, 0.125f);
            vec_add_random_offset(acceleration, PER_SEC_SQ(30));
            colorStart = FastTweenColor(0x8000EEEE, 0x8000FF90, math_random_float_range(0.0f, 1.0f));
            colorEnd = FastTweenColor(0xFFEE, 0xFFEE, math_random_float_range(0.0f, 1.0f));
            part_spawn_trail(position, velocity, acceleration, colorStart, colorEnd, 10, 30, FloatToInt(math_random_float_range(15.0f, 75.0f)), -1);
        }
    }
}
