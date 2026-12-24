#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 offset[4]; /* from the anchor */
    f32 velocity[3];
    Moby *anchor; /* or 0 */
} AnchoredFading;

/* Updates a drifting particle, which moves along with its anchor if it has one, and fades it out as time runs out. */
void part_update_anchored_fading(Particle *particle)
{
    AnchoredFading *data = (AnchoredFading *)particle->data;

    if (data->anchor != 0) {
        data->offset[0] += data->velocity[0];
        data->offset[1] += data->velocity[1];
        data->offset[2] += data->velocity[2];
        FastVecAdd(particle->position, data->anchor->position, data->offset);
    } else {
        particle->position[0] += data->velocity[0];
        particle->position[1] += data->velocity[1];
        particle->position[2] += data->velocity[2];
    }
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    } else if (data->anchor != 0) {
        particle->color = FastTweenColor(particle->color & PARTICLE_RGB, particle->color,
                                         IntToFloat(particle->timer - 1) / IntToFloat(particle->timer));
    } else {
        particle->color = FastTweenColor(0, particle->color,
                                         IntToFloat(particle->timer - 1) / IntToFloat(particle->timer));
    }
}
