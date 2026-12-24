#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 growth; /* added to the size each frame */
    f32 alpha; /* 0 to 1 */
} FadingDrift;

/* Updates a particle that drifts, slows down and fades out until it is invisible. */
void part_update_fading_drift(Particle *particle)
{
    FadingDrift *drift = (FadingDrift *)particle->data;
    float alpha;

    if (FastDecTimer(&particle->timer)) {
        goto kill;
    }
    particle->size += drift->growth;
    particle->spin++;
    alpha = drift->alpha - 0.01f;
    drift->alpha = alpha > 0.0f ? alpha : 0.0f;
    particle->color &= PARTICLE_RGB;
    particle->color |= FloatToInt(drift->alpha * 255.0f) << 24;
    if (drift->alpha <= 0.0f) {
kill:
        part_kill(particle);
    } else {
        FastVecAdd(particle->position, particle->position, drift->velocity);
        FastVecScale(drift->velocity, drift->velocity, 0.98f);
    }
}
