/* KEPT: built with -G8, as retail reads g_particle_side_length through $gp, and with -g, because its line label puts two
   nops before a divide. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* Copy the xyz components and clear the fourth word. Adapted from RAC1. */
static __inline__ void particle_copy_xyz(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    *(int *)&dst[3] = 0;
}

typedef struct {
    float f[4];
} Vec16;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 life; /* what the timer started with */
    u8 spin_speed;
    u8 max_alpha;
    f32 velocity[3];
    Moby *owner; /* 0: it only drifts */
} OwnerOrbit;

#define FIRST_FRAMES 5 /* in which it goes to its middle size and half its alpha */

extern void vec_transform_or_copy(void *out, void *vector);
extern void FastVecCross(void *out, void *a, void *b);
extern char g_hero_state_block[]; /* a vector that points up (assumed) */
extern float g_particle_side_length __attribute__((sda));

/* Updates a particle that circles its owner: near the owner it moves sideways and towards it. Its size goes from one
   value to another and it fades. */
void UpdateOwnerOrbitingParticle(Particle *particle)
{
    OwnerOrbit *orbit = (OwnerOrbit *)particle->data;
    Vec16 velocity;
    float to_owner[4], side[4];
    float *velocity_out;
    float progress;
    int alpha;

    particle->spin += orbit->spin_speed;
    if (orbit->life - particle->timer < FIRST_FRAMES + 1) {
        progress = (float)(orbit->life - particle->timer) * 0.2f;
        particle->size = orbit->start_size + ((orbit->end_size + orbit->start_size) * 0.5f - orbit->start_size) * progress;
        {
            int half_alpha = orbit->max_alpha >> 1;
            int max_alpha = orbit->max_alpha;

            alpha = FloatToInt((float)max_alpha + (float)(half_alpha - max_alpha) * progress);
        }
    } else {
        progress = IntToFloat(orbit->life - (FIRST_FRAMES + 1));
        progress = (float)particle->timer / progress;
        particle->size = orbit->end_size + ((orbit->end_size + orbit->start_size) * 0.5f - orbit->end_size) * progress;
        alpha = FloatToInt((float)(orbit->max_alpha >> 1) * progress);
    }
    particle->color = (alpha << 24) | (particle->color & PARTICLE_RGB);
    particle_copy_xyz(velocity.f, orbit->velocity);
    FastVecAdd(particle->position, particle->position, &velocity);
    vec_transform_or_copy(particle->position, particle->position);
    if (orbit->owner != 0) {
        FastVecSub(to_owner, orbit->owner->position, particle->position);
        /* BUG: only the upper limits are tested, so any place on the far side of the owner counts as near too. */
        if ((to_owner[0] <= 2.0f) && (to_owner[1] <= 2.0f)) {
            FastVecCross(side, to_owner, g_hero_state_block);
            vec_scale_to_length(side, side, g_particle_side_length);
            FastVecAdd(particle->position, particle->position, side);
            if ((to_owner[0] <= 0.5f) && (to_owner[1] <= 0.5f)) {
                vec_scale_to_length(velocity.f, to_owner, 0.03f);
            } else {
                vec_scale_to_length(velocity.f, to_owner, FastVecLength(velocity.f));
            }
            velocity.f[2] += 0.02f;
            velocity_out = orbit->velocity;
            velocity_out[0] = velocity.f[0];
            velocity_out[1] = velocity.f[1];
            velocity_out[2] = velocity.f[2];
        }
    }
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
