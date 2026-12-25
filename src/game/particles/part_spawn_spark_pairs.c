/* KEPT: the qcopy options (config/cflags.txt), which keep the loop count's decrement below the 16-byte copy. */
#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

#define SPARK_LIFE 30
#define YELLOW 0x7F207F7F
#define WHITE 0x7F7F7F7F

extern void vec_build_spherical_offset(float *out, float length, float yaw, float pitch);
/* KEPT: the three floats before the last int: retail sets them up in that order at every call. */
extern Particle *part_spawn_ground_effect(float *position, int life, int color, int picture, int spin_side,
                                          float *velocity, float size_start, float size_end, float gravity,
                                          int position_w);

/* Throws count pairs of sparks upwards in random directions, a yellow one and a smaller white one that spins the
   other way. The caller's position moves a little with each pair. */
void part_spawn_spark_pairs(float *position, int count)
{
    float velocity[4];
    float unused_copy[4];
    float pitch;
    float yaw;
    float size;
    int side;
    int i;
    float *copy;

    if (count > 0) {
        i = count;
        copy = unused_copy;
        do {
            size = math_random_float_range(0.1f, 0.25f);
            side = math_random_int_below(2);
            if (side == 0) {
                side = side - 1;
            }
            yaw = math_random_angle();
            pitch = math_random_float_range(0.3490659f /* 20 degrees */, 1.5358899f /* 88 degrees */);
            vec_build_spherical_offset(velocity, math_random_float_range(0.05f, 0.1f), yaw, pitch);
            /* BUG: the position is saved, but the sparks and the next pair use the moved one. */
            *(Quad *)copy = *(Quad *)position;
            position[0] = position[0] + math_random_signed_float_range(0.0f, 0.15f);
            position[1] = position[1] + math_random_signed_float_range(0.0f, 0.15f);
            position[2] = position[2] + math_random_signed_float_range(0.0f, 0.15f);
            part_spawn_ground_effect(position, SPARK_LIFE, YELLOW, 0, side, velocity, size * 0.1f, size, 0.006f, 0);
            part_spawn_ground_effect(position, SPARK_LIFE, WHITE, 1, -side, velocity, size * 0.07f, size * 0.7f, 0.006f,
                                     0);
        } while (--i != 0);
    }
}
