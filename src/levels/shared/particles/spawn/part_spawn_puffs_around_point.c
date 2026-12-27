#include "common.h"
#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

/* The moby's own data, as far as this function reads it. */


/* Spawns count flat puffs that grow and fade, each at a random place at most 0.6 from a point of the moby's. */
void part_spawn_puffs_around_point(Moby *moby, int count)
{
    float position[4];
    float angle, radius, start_size, end_size;
    MuckdwellerVars *vars;
    int life, i;

    vars = moby->pvars;
    for (i = 0; i < count; i++) {
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.6f);
        start_size = math_random_float_range(0.0f, 1.5f);
        end_size = math_random_float_range(1.5f, 5.5f);
        life = math_random_int_range(100, 160);
        position[0] = FastCos(angle) * radius;
        position[1] = FastSin(angle) * radius;
        position[2] = 0.0f;
        FastVecAdd(position, position, &vars->mouth_x);
        part_spawn_glow_l01(position, 0x30305020, 0x182810, start_size, end_size, life);
    }
}
