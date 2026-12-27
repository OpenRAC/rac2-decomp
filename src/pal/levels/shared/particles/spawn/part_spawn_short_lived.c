#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "structs/particles/attached_rotating.h"

/* part_spawn_short_lived_pal, the PAL copy of part_spawn_short_lived: the same C, where scale math_random_int_range(10, 30). */
extern u8 *g_part_tex_short_lived_l08;
/* Spawns a short-lived particle at a position with a velocity, a random size and color, linked to an owner (PAL: 50 Hz lifetime). */
Particle *part_spawn_short_lived_pal(void *position, void *velocity, int max_alpha, Moby *owner)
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
        life = PAL_FRAMES(math_random_int_range(10, 30));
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
