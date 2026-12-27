#include "common.h"
#include "pal_units.h"
#include "structs/particles/burst_ember.h"

#define ONE_ALPHA 0x01000000 /* 1 of 255 alpha in Particle.color */
#define PARTICLE_ALPHA 0xFF000000 /* the alpha in Particle.color */

extern void scale_vector_xyz_in_place(float *tmp, char *v, float k);

/* Drifting particle that slows by 0.95 each frame, rises slowly, and fades out in alpha.
   (PAL: 50 Hz timings) */
void part_update_drifting_fade_pal(Particle *particle)
{
    float scratch[4]; /* the helpers write here what nothing reads */
    f32 *velocity;
    int color;

    velocity = (f32 *)particle->data;
    scale_vector_xyz_in_place(scratch, velocity, 0.95f);
    velocity[2] += PAL_ACCEL(PER_SEC_SQ(5));
    add_vectors(scratch, particle->position, velocity);

    color = particle->color - 2 * ONE_ALPHA;
    particle->color = color;
    /* No alpha is left, or it went below 0: it never starts with more than 0x5F. */
    if ((((unsigned)(color & PARTICLE_ALPHA) - 1) > 0x5EFFFFFF) || FastDecTimer(&particle->timer)) {
        part_kill(particle);
    } else {
        particle->size += (PARTICLE_SIZE_ONE - particle->size) * 0.07f;
        particle->spin++;
    }
}
