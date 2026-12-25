#include "common.h"
#include "vector_math.h"

/* A particle of the sheepinator, which has a pool of its own. Names are (assumed) but for direction and owner. */
typedef struct {
    /* 0x00 */ f32 direction[3];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ void *owner; /* 0: the slot is free */
    /* 0x14 */ f32 length;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 life;
    /* 0x20 */ f32 unk_20; /* random, -1 to 1 */
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 side; /* -1 or 1 */
    /* 0x2C */ f32 unk_2C;
} PoolParticle;

#define POOL_PARTICLE_COUNT 64

extern PoolParticle *g_pool_particles __attribute__((section(".sdata")));
extern int func_001163B0(void); /* rand */

/* Starts a particle in the first free slot of the pool, in a random direction. It does nothing when the pool is
   full. */
void part_spawn_pool_particle(void *owner)
{
    PoolParticle *particle;
    int i;

    for (i = 0; i < POOL_PARTICLE_COUNT; i++) {
        particle = &g_pool_particles[i];
        if (particle->owner == 0) {
            particle->direction[0] = math_random_float_range(-1.0f, 1.0f);
            particle->direction[1] = math_random_float_range(-1.0f, 1.0f);
            particle->direction[2] = math_random_float_range(-1.0f, 1.0f);
            /* BUG: the length is set only below, so this uses the one of the last particle in the slot (assumed). */
            vec_scale_to_length(particle->direction, particle->direction, particle->length);
            particle->life = particle->timer = math_random_int_range(20, 50);
            particle->unk_20 = math_random_float_range(-1.0f, 1.0f);
            particle->owner = owner;
            particle->unk_24 = 0;
            particle->side = (func_001163B0() & 1) ? -1.0f : 1.0f;
            particle->unk_2C = 1.0f;
            particle->length = math_random_float_range(0.7f, 0.9f);
            return;
        }
    }
}
