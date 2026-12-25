#ifndef STRUCTS_PARTICLES_SPINNING_FALL_H
#define STRUCTS_PARTICLES_SPINNING_FALL_H

#include "common.h"

/* Particle.data of PARTICLE_SPINNING_FALL. */
typedef struct {
    f32 velocity[4];
    f32 floor_z; /* it is gone below this */
    s32 spin_speed; /* only the low byte counts */
    f32 gravity; /* works from the end of the timer on */
    s32 unk_1C; /* the update does not read it */
} SpinningFall;

#endif /* STRUCTS_PARTICLES_SPINNING_FALL_H */
