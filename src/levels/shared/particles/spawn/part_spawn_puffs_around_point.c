#include "structs/moby.h"
#include "vector_math.h"

/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x380];
    /* 0x380 */ f32 puff_center[4];
} PuffVars;

extern void *part_l01_spawn_glow(void *position, int start_color, int end_color, float start_size, float end_size,
                                 int life);

/* Spawns count flat puffs that grow and fade, each at a random place at most 0.6 from a point of the moby's. */
void part_spawn_puffs_around_point(Moby *moby, int count)
{
    float position[4];
    float angle, radius, start_size, end_size;
    PuffVars *vars;
    int life, i;

    vars = moby->pvars;
    for (i = 0; i < count; i++) {
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.6f);
        start_size = math_random_float_range(0.0f, 1.5f);
        end_size = math_random_float_range(1.5f, 5.5f);
        life = math_random_int_range(100, 160);
        position[0] = math_fast_sin_or_cos_a(angle) * radius;
        position[1] = math_fast_sin_or_cos_b(angle) * radius;
        position[2] = 0.0f;
        FastVecAdd(position, position, vars->puff_center);
        part_l01_spawn_glow(position, 0x30305020, 0x182810, start_size, end_size, life);
    }
}
