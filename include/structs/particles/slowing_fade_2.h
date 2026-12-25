#ifndef STRUCTS_PARTICLES_SLOWING_FADE_2_H
#define STRUCTS_PARTICLES_SLOWING_FADE_2_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_SLOWING_FADE_2. */
typedef struct {
    f32 velocity[4];
    s32 fade_frames; /* it fades out in the last ones of its life */
    s32 spin_speed; /* only the low byte counts */
    f32 full_size; /* twice the first size; the update does not read it */
    f32 gravity;
} SlowingFade;

#endif /* STRUCTS_PARTICLES_SLOWING_FADE_2_H */
