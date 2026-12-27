#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"

extern void *part_spawn_ground_effect(float *, int, int, int, int, float *, float, float, float, int);

/* Throws `count` sparks from the position: each is a random direction and a random drift of
   the position itself, and goes out as a pair of particles, one of each sign. */
void part_spawn_spark_pairs_l00_pal(float *position, int count)
{
    float dir[4];
    float unused_copy[4];
    float pitch;
    float yaw;
    float scale;
    int side;
    int i;
    float *copy;

    if (count > 0) {
        i = count;
        copy = unused_copy;
        do {
            scale = math_random_float_range(0.1f, 2.0f);
            side = math_random_int_below(2);
            if (side == 0)
                side = side - 1;
            yaw = math_random_angle();
            pitch = math_random_float_range(DEG(20), 1.5358899f);
            vec_build_spherical_offset(dir, math_random_float_range(0.05f, 0.1f), yaw, pitch);
            vec_copy(copy, position);
            position[0] = position[0] + math_random_signed_float_range(0.0f, 0.15f);
            position[1] = position[1] + math_random_signed_float_range(0.0f, 0.15f);
            position[2] = position[2] + math_random_signed_float_range(0.0f, 0.15f);
            part_spawn_ground_effect(position, 0x19, 0x7F207F7F, 0, side, dir, scale * 0.1f, scale, 0.003f, 0);
            part_spawn_ground_effect(position, 0x19, 0x7F7F7F7F, 1, -side, dir, scale * 0.07f, scale * 0.7f, 0.003f, 0);
        } while (--i != 0);
    }
}
