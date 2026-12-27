#include "common.h"
#include "units.h"
#include "vector_math.h"

#define PUFF_LIFE 30
#define YELLOW 0x7F207F7F
#define WHITE 0x7F7F7F7F

extern void *part_spawn_ground_effect(float *, int, int, int, int, float *, int, float, float, float);

/* Spawns two small puffs that drift away from a point with random speed and size. */
void part_spawn_drifting_puff_pair_pal(float *position, int unused, int basis)
{
    float velocity[4];
    float scale = math_random_float_range(0.1f, 0.25f);
    int coin = math_random_int_below(2);
    int side;
    float yaw, pitch;

    if (coin == 0)
        coin = coin - 1;
    side = coin;
    yaw = math_random_angle();
    pitch = math_random_float_range(DEG(20) /* 20 degrees */, 1.5358899f /* 88 degrees */);

    vec_build_spherical_offset(velocity, math_random_float_range(0.05f, 0.1f), yaw, pitch);
    FastVecAdd(velocity, velocity, basis);
    position[0] = position[0] + math_random_signed_float_range(0.0f, 0.15f);
    position[1] = position[1] + math_random_signed_float_range(0.0f, 0.15f);
    part_spawn_ground_effect(position, 0x19, 0x7F207F7F, 0, side, velocity, 0, scale * 0.1f, scale,
                  0.006f);
    part_spawn_ground_effect(position, 0x19, 0x7F7F7F7F, 1, -side, velocity, 0, scale * 0.07f,
                  scale * 0.7f, 0.006f);
}
