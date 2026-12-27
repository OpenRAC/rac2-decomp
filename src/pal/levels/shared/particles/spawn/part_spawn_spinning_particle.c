#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particles/particle_trail.h"

extern u8 *g_spinning_particle_bytes; /* the pictures */

/* Spawns a spinning particle at position with the given velocity, colour and size. */
Particle *part_spawn_spinning_particle_pal(float size, float gravity, VecQuad *position, VecQuad *velocity, int color,
                                       int end_color, int life, int has_trail, int picture, int blend, int position_w)
{
    Particle *particle;

    if (!life) {
        return 0;
    }
    particle = part_alloc(PARTICLE_TRAIL);
    if (particle) {
        FadingTrail *trail;

        *(VecQuad *)particle->position = *position;
        particle->position[3] = IntToFloat(position_w);
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 10);
        if (blend != -1) {
            particle->blend = blend;
        } else {
            particle->blend = PARTICLE_ADDS;
        }
        particle->shape = 0;
        particle->size = size;
        particle->spin = rand();
        if (picture == -1) {
            particle->texture = *g_spinning_particle_bytes;
        } else {
            particle->texture = g_spinning_particle_bytes[picture];
        }
        trail = (FadingTrail *)particle->data;
        particle->timer = life;
        trail->life = life;
        trail->size = size;
        trail->start_color = color;
        trail->end_color = end_color;
        trail->has_trail = has_trail;
        *(VecQuad *)trail->velocity = *velocity;
        trail->gravity = gravity * PAL_ACCEL(PER_SEC_SQ(1)) /* 1 / (60 * 60) */;
    }
    return particle;
}
