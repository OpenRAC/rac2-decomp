#include "common.h"
#include "units.h"
#include "vector_math.h"

extern void *part_spawn_ground_effect(float *, int, int, int, int, float *, int, float, float, float);

/* Spawns two small puffs that drift away from a point with random speed and size. */
void part_spawn_drifting_puff_pair_pal(float *self, int unused, int basis)
{
    float vec[4];
    float scale = math_random_float_range(0.1f, 0.25f);
    int coin = math_random_int_below(2);
    int sign;
    float angle, elevation;

    if (coin == 0)
        coin = coin - 1;
    sign = coin;
    angle = math_random_angle();
    elevation = math_random_float_range(DEG(20), 1.5358899f);

    vec_build_spherical_offset(vec, math_random_float_range(0.05f, 0.1f), angle, elevation);
    FastVecAdd(vec, vec, basis);
    self[0] = self[0] + math_random_signed_float_range(0.0f, 0.15f);
    self[1] = self[1] + math_random_signed_float_range(0.0f, 0.15f);
    part_spawn_ground_effect(self, 0x19, 0x7F207F7F, 0, sign, vec, 0, scale * 0.1f, scale,
                  0.006f);
    part_spawn_ground_effect(self, 0x19, 0x7F7F7F7F, 1, -sign, vec, 0, scale * 0.07f,
                  scale * 0.7f, 0.006f);
}
