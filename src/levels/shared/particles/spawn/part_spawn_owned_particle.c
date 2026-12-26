/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/owner_orbiting.h"
#include "vector_math.h"


extern void *moby_get_private_value_0(Moby *moby);
extern u8 *g_owned_particle_byte; /* the picture */

/* Spawns a particle that circles its owner when it comes near; owner may be 0. turn is 0 for upright, 1 for an
   eighth of a turn, and random for the rest. Sizes are parts of PARTICLE_SIZE_ONE. */
Particle *part_spawn_owned_particle(float end_size, float start_size, VecQuad *position, int life, int color, int turn,
                                    int spin_speed, float *velocity, Moby *owner)
{
    Particle *particle = part_alloc(PARTICLE_OWNER_ORBITING);

    if (particle) {
        OwnerOrbit *orbit = (OwnerOrbit *)particle->data;

        *(VecQuad *)particle->position = *position;
        particle->color = color;
        particle->blend = PARTICLE_ADDS;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 2);
        particle->shape = 0;
        particle->texture = *g_owned_particle_byte;
        particle->timer = life;
        particle->size = end_size * PARTICLE_SIZE_ONE;
        if (turn == 0) {
            particle->spin = 0;
        } else if (turn == 1) {
            particle->spin = 32;
        } else {
            particle->spin = math_random_int_below(255);
        }
        orbit->end_size = particle->size;
        orbit->life = life;
        orbit->spin_speed = spin_speed;
        orbit->start_size = start_size * PARTICLE_SIZE_ONE;
        orbit->max_alpha = color >> 24;
        orbit->owner = owner;
        orbit->unk_1C = 0;
        if (owner) {
            char *values = moby_get_private_value_0(owner);

            if (values) {
                orbit->unk_1C = *(float *)(values + 0x10);
            }
        }
        {
            float *velocity_out = orbit->velocity;

            velocity_out[0] = velocity[0];
            velocity_out[1] = velocity[1];
            velocity_out[2] = velocity[2];
        }
    }
    return particle;
}
