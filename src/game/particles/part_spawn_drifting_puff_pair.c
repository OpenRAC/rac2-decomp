#include "structs/particle.h"
#include "vector_math.h"

#define PUFF_LIFE 30
#define YELLOW 0x7F207F7F
#define WHITE 0x7F7F7F7F

extern void vec_build_spherical_offset(float *out, float length, float yaw, float pitch);
extern Particle *part_spawn_ground_effect(float *position, int life, int color, int picture, int spin_side,
                                          float *velocity, int position_w, float size_start, float size_end,
                                          float gravity);

/* Spawns two puffs that fly upwards at a random speed added to a velocity, a yellow one and a smaller white one that
   spins the other way. The caller's position is moved a little too. */
void part_spawn_drifting_puff_pair(float *position, int unused, void *base_velocity)
{
    float velocity[4];
    float size = math_random_float_range(0.1f, 0.25f);
    int coin = math_random_int_below(2);
    int side;
    float yaw, pitch;

    if (coin == 0) {
        coin = coin - 1;
    }
    side = coin;
    yaw = math_random_angle();
    pitch = math_random_float_range(0.3490659f /* 20 degrees */, 1.5358899f /* 88 degrees */);

    vec_build_spherical_offset(velocity, math_random_float_range(0.05f, 0.1f), yaw, pitch);
    FastVecAdd(velocity, velocity, base_velocity);
    position[0] = position[0] + math_random_signed_float_range(0.0f, 0.15f);
    position[1] = position[1] + math_random_signed_float_range(0.0f, 0.15f);
    part_spawn_ground_effect(position, PUFF_LIFE, YELLOW, 0, side, velocity, 0, size * 0.1f, size, 0.006f);
    part_spawn_ground_effect(position, PUFF_LIFE, WHITE, 1, -side, velocity, 0, size * 0.07f, size * 0.7f, 0.006f);
}
