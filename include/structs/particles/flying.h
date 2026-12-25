#ifndef STRUCTS_PARTICLES_FLYING_H
#define STRUCTS_PARTICLES_FLYING_H

#include "common.h"

/* Particle.data of PARTICLE_FLYING. */
typedef struct {
    f32 direction[3];
    s32 color; /* without alpha */
    u8 spin_speed;
    u8 duration; /* what the timer started with */
    u8 alpha;
    u8 is_fading;
    f32 size_start;
    f32 size_end;
    f32 speed;
} Flying;

#endif /* STRUCTS_PARTICLES_FLYING_H */
