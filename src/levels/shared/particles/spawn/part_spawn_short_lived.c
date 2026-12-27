#include "common.h"
/* KEPT: built with -g, for the nop that its line label puts before the divide. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/attached_rotating.h"
#include "vector_math.h"

extern u8 *g_part_tex_short_lived_l08;

/* Spawns a white light of a random size that flies for 10 to 30 frames, flickers and fades out. */
Particle *part_spawn_short_lived(void *position, void *velocity, int max_alpha, Moby *owner)
{
    Particle *particle = part_alloc(PARTICLE_ATTACHED_ROTATING);

    if (particle) {
        Flicker *flicker;
        int life;

        qcopy(particle->position, position);
        flicker = (Flicker *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        particle->shape = 0;
        particle->blend = PARTICLE_ADDS;
        particle->size = math_random_float_range(8000.0f, 50000.0f);
        particle->spin = math_random_int_below(256);
        particle->texture = *g_part_tex_short_lived_l08;
        life = math_random_int_range(10, 30);
        particle->timer = life;
        {
            float life_f = IntToFloat((s16)life);

            flicker->owner = owner;
            flicker->inv_life = 1.0f / life_f;
        }
        flicker->max_alpha = max_alpha;
        flicker->rgb = 0x7F7F7F;
        flicker->mode = FLICKER_FLIES;
        qcopy(flicker->velocity, velocity);
        particle->color = (max_alpha << 24) | 0x7F7F7F;
    }
    return particle;
}
