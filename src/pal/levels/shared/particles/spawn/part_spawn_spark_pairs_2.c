#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"

extern unsigned char *part_spawn_ground_effect(float life, void *position, int size, float secondLife, int color, int mode, int flag, float *vector, float third, int counter);

/* Spawns eight pairs of sparks that fly out of a position in random directions (PAL). */
void part_spawn_spark_pairs_2_l00_pal(void *position, int color)
{
    float velocity[4] __attribute__((aligned(16)));
    float place[4] __attribute__((aligned(16)));
    float size;
    float speed;
    float yaw;
    float pitch;
    int side;
    Particle *particle;
    int i = 7;
    do {
        size = math_random_float_range(1.0f, 6.0f);
        side = math_random_int_below(2);
        if (side == 0)
            side--;
        speed = math_random_float_range(0.5f, 6.0f) * 0.020000001f;
        yaw = math_random_angle();
        pitch = math_random_angle();
        vec_build_spherical_offset(velocity, speed, yaw, pitch);
        qcopy(place, position);
        place[0] += math_random_signed_float_range(0.0f, 0.1f);
        place[1] += math_random_signed_float_range(0.0f, 0.1f);
        place[2] += math_random_signed_float_range(0.0f, 0.1f);
        particle = part_spawn_ground_effect(size * 0.1f, place, 17, size, color | 0x7F000000, 0, side, velocity, 0.0f, 1);
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 112;
        particle = part_spawn_ground_effect(size * 0.04f, place, 17, size * 0.4f, 0x7F7F7F7F, 1, -side, velocity, 0.0f, 1);
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 112;
        i--;
    } while (i >= 0);
}
