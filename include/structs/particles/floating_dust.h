#ifndef STRUCTS_PARTICLES_FLOATING_DUST_H
#define STRUCTS_PARTICLES_FLOATING_DUST_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_FLOATING_DUST. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    u8 unk_10[4];
    s16 fade_time; /* it fades out in this many last frames */
    s16 spin_speed; /* only the low byte counts */
    f32 full_size; /* twice the first size; the update does not read it */
    f32 sway_angle;
} FloatingDust;

#endif /* STRUCTS_PARTICLES_FLOATING_DUST_H */
