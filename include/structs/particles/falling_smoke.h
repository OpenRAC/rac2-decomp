#ifndef STRUCTS_PARTICLES_FALLING_SMOKE_H
#define STRUCTS_PARTICLES_FALLING_SMOKE_H

#include "common.h"

/* Particle.data of PARTICLE_FALLING_SMOKE. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    u8 unk_10[4];
    s16 fade_frames; /* it fades out in the last ones of its life */
    s16 spin_speed; /* only the low byte counts */
    f32 full_size; /* twice the first size; the update does not read it */
    f32 sway_angle;
} FallingSmoke;

#endif /* STRUCTS_PARTICLES_FALLING_SMOKE_H */
