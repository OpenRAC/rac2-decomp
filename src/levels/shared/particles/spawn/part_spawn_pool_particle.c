#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/pool_particles.h"

#define POOL_PARTICLE_COUNT 64

extern PoolParticles *g_glow_ring_entries_l00 __attribute__((section(".sdata")));

/* Starts a particle in the first free slot of the pool, in a random direction. It does nothing when the pool is
   full. */
void part_spawn_pool_particle(void *owner)
{
    PoolParticles *particle;
    int i;

    for (i = 0; i < POOL_PARTICLE_COUNT; i++) {
        particle = &g_glow_ring_entries_l00[i];
        if (particle->owner == 0) {
            particle->direction[0] = math_random_float_range(-1.0f, 1.0f);
            particle->direction[1] = math_random_float_range(-1.0f, 1.0f);
            particle->direction[2] = math_random_float_range(-1.0f, 1.0f);
            /* BUG: the length is set only below, so this uses the one of the last particle in the slot (assumed). */
            vec_scale_to_length(particle->direction, particle->direction, particle->length);
            particle->life = particle->timer = math_random_int_range(20, 50);
            particle->unk_020 = math_random_float_range(-1.0f, 1.0f);
            particle->owner = owner;
            particle->unk_024 = 0;
            particle->side = (rand() & 1) ? -1.0f : 1.0f;
            particle->unk_2_C = 1.0f;
            particle->length = math_random_float_range(0.7f, 0.9f);
            return;
        }
    }
}
