#include "common.h"
#include "globals/part_tex_by_type.h"
#include "structs/particle.h"
#include "game/particles.h"
#include "vector_math.h"
#include "globals/particle_texture_table.h"

#include "structs/vector.h"
typedef struct Gparticle {
    char pad0[2];
    unsigned char f2;
} Gparticle;
extern PartTexByType g_particle_texture_table;
extern Vec4 g_zero_vector __attribute__((sda));

/* Spawns eight pairs of grey and blue puffs around a point halfway along the velocity. */
/* The size is set once ahead of the loop, so gcse's constant propagation writes it directly
 * into both calls and it is not hoisted into a callee-saved register. */
void SpawnRandomParticlePairs_pal(VecQuad *a0, void *velocity)
{
    Vec4 base;
    float vel[3];
    float pos[3];
    int i;
    int rnd;
    Particle *p;
    float size = 35700.0f;

    qcopy(&base, a0);
    FastVecScale(vel, velocity, 0.5f);
    FastVecAdd(&base, &base, vel);
    i = 8;
    do {
        i--;
        pos[0] = base.f[0] + math_random_signed_float_range(0.005f, 0.035f);
        pos[1] = base.f[1] + math_random_signed_float_range(0.005f, 0.035f);
        pos[2] = base.f[2] + math_random_signed_float_range(0.005f, 0.035f);
        rnd = math_random_int_below(0xFF);
        p = part_spawn_gravity_fade(pos, &g_zero_vector, 3, 0x808080, rnd, 0x7F, 0x3F, size, size, 0.0f, 1);
        if (p != 0)
            p->texture = g_particle_texture_table.burst_colors[1];
        p = part_spawn_gravity_fade(pos, &g_zero_vector, 3, 0x406080, rnd, 0x10, 8, size, size, 0.0f, 1);
        if (p != 0)
            p->texture = *g_particle_texture_table.spark_colors;
    } while (i >= 0);
}
