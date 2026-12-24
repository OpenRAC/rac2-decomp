#include "structs/particle.h"
#include "vector_math.h"

/* FadingPuff.state */
enum {
    PUFF_FADES_IN = 0, /* for 10 frames, then PUFF_FADES_OUT */
    PUFF_FADES_OUT = 1, /* for 20 frames */
    PUFF_FADES_OUT_FROM_MAX = 2, /* from max_alpha, over max_timer */
    PUFF_FADES_IN_TO_MAX = 3 /* up to max_alpha, then PUFF_FADES_OUT_FROM_MAX */
};

/* The type's own data, at Particle.data. */
typedef struct {
    s32 color; /* without alpha */
    s32 state;
    u8 spin_speed;
    u8 unk_09;
    u8 max_alpha;
    u8 max_timer;
    f32 size_factor; /* each frame */
    f32 velocity[3];
    f32 fade_in_time; /* frames, for PUFF_FADES_IN_TO_MAX */
} FadingPuff;

extern void vec_transform_or_copy(void *out, void *vector);

/* Returns the fraction remaining / lifetime. */
static __inline__ float ParticleLifetimeFraction(float remaining, float lifetime)
{
    return remaining / lifetime;
}

/* Updates a puff that drifts, spins and changes size; its state says how it fades in and out. */
void part_update_fading_puff(Particle *particle)
{
    FadingPuff *puff = (FadingPuff *)particle->data;
    float *position = particle->position;
    float fraction;
    float lifetime;
    int color;
    int rgb;
    int alpha;

    particle->spin += puff->spin_speed;
    FastVecAdd(position, position, puff->velocity);
    /* Not 0: from its second frame on it moves along with what the hero stands on (assumed). */
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == 2.0f) {
            vec_transform_or_copy(position, position);
        }
        particle->position[3] = 2.0f;
    }
    particle->size *= 1.0f + (puff->size_factor - 1.0f);
    if (puff->state == PUFF_FADES_IN) {
        if (FastDecTimer(&particle->timer)) {
            puff->state = PUFF_FADES_OUT;
            particle->timer = 20;
            color = puff->color | 0x7F000000;
        } else {
            alpha = FloatToInt((float)(10 - particle->timer) * 9.6f);
            rgb = puff->color;
            color = ((alpha + 32) << 24) | rgb;
        }
    } else if (puff->state == PUFF_FADES_OUT_FROM_MAX) {
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
            return;
        }
        lifetime = IntToFloat(puff->max_timer);
        alpha = FloatToInt((float)puff->max_alpha * ParticleLifetimeFraction((float)particle->timer, lifetime));
        color = (alpha << 24) | (puff->color & PARTICLE_RGB);
    } else if (puff->state == PUFF_FADES_IN_TO_MAX) {
        FastDecTimer(&particle->timer);
        fraction = IntToFloat(puff->max_timer - particle->timer) / puff->fade_in_time;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        particle->color = (FloatToInt((float)puff->max_alpha * fraction) << 24) | (puff->color & PARTICLE_RGB);
        if (puff->max_timer - particle->timer >= FloatToInt(puff->fade_in_time)) {
            alpha = FloatToInt(puff->fade_in_time);
            puff->state = PUFF_FADES_OUT_FROM_MAX;
            puff->max_timer -= alpha;
        }
        return;
    } else {
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
            return;
        }
        color = (FloatToInt((float)particle->timer * 6.35f) << 24) | puff->color;
    }
    particle->color = color;
}
