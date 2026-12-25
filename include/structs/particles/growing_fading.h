#ifndef STRUCTS_PARTICLES_GROWING_FADING_H
#define STRUCTS_PARTICLES_GROWING_FADING_H

#include "common.h"

/* Particle.data of PARTICLE_GROWING_FADING. */
typedef struct {
    f32 velocity[4];
    s32 alpha;
    s32 color;
    s32 life; /* what the timer started with */
} GrowingFading;

#endif /* STRUCTS_PARTICLES_GROWING_FADING_H */
