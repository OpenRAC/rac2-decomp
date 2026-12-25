#ifndef STRUCTS_PARTICLES_PARTICLE_TRAIL_H
#define STRUCTS_PARTICLES_PARTICLE_TRAIL_H

#include "common.h"

/* Particle.data of PARTICLE_TRAIL. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    s32 start_color;
    s32 end_color;
    s16 life; /* what the timer started with */
    s16 has_trail; /* it throws off sparks */
    f32 size; /* the update does not read it */
} FadingTrail;

#endif /* STRUCTS_PARTICLES_PARTICLE_TRAIL_H */
