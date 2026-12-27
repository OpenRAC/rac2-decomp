#ifndef STRUCTS_PARTICLES_PART_UPDATE_FALLING_DRIFT_H
#define STRUCTS_PARTICLES_PART_UPDATE_FALLING_DRIFT_H

#include "common.h"
#include "structs/particle.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 floor_z; /* it is gone below this */
    u8 spin_speed;
    u8 unk_15[3];
    f32 gravity; /* works from the end of the timer on */
    f32 *carry_velocity; /* added to its own */
} FallingDrift;

#endif
