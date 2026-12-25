#ifndef STRUCTS_PARTICLES_GROWING_STEP_FADE_H
#define STRUCTS_PARTICLES_GROWING_STEP_FADE_H

#include "common.h"

/* Particle.data of PARTICLE_GROWING_STEP_FADE: a splat that grows, drifts slowly and fades out. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 size_step;
} GrowingSplat;

#endif /* STRUCTS_PARTICLES_GROWING_STEP_FADE_H */
