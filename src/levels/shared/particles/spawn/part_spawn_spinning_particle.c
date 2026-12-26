#include "names.h"
#include "game/math.h"
/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/particle_trail.h"
#include "vector_math.h"


extern u8 *g_spinning_particle_bytes; /* the pictures */

/* Spawns a spark that falls and changes its colour, like part_spawn_spark but with gravity, in units per second
   squared. Picture and blend may be -1 for the usual ones. It does nothing when life is 0. */
Particle *part_spawn_spinning_particle(float size, float gravity, VecQuad *position, VecQuad *velocity, int color,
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
        trail->gravity = gravity * PER_SEC_SQ(1) /* 1 / (60 * 60) */;
    }
    return particle;
}
