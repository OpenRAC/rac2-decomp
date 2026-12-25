#include "structs/particle.h"
#include "vector_math.h"

#define SPARK_LIFE 20
#define WHITE 0x7F7F7F7F

/* KEPT: the floats stand between the others; they go to registers of their own. */
extern Particle *part_spawn_ground_effect(float end_size, void *position, int life, float start_size, int color,
                                          int turn, int spin_speed, float *velocity, float gravity, int carry);

/* Throws eight pairs of sparks in random directions, one in a colour and a smaller white one that spins the other
   way. */
void part_l00_spawn_spark_pairs_2(void *position, int color)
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
        if (side == 0) {
            side--;
        }
        speed = math_random_float_range(0.5f, 6.0f) * (1.0f / 60.0f);
        yaw = math_random_angle();
        pitch = math_random_angle();
        vec_build_spherical_offset(velocity, speed, yaw, pitch);
        qcopy(place, position);
        place[0] += math_random_signed_float_range(0.0f, 0.1f);
        place[1] += math_random_signed_float_range(0.0f, 0.1f);
        place[2] += math_random_signed_float_range(0.0f, 0.1f);
        particle = part_spawn_ground_effect(size * 0.1f, place, SPARK_LIFE, size, color | 0x7F000000, 0, side, velocity,
                                            0.0f, 1);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        particle = part_spawn_ground_effect(size * 0.04f, place, SPARK_LIFE, size * 0.4f, WHITE, 1, -side, velocity,
                                            0.0f, 1);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        i--;
    } while (i >= 0);
}
