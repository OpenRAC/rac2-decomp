#ifndef STRUCTS_PARTICLES_SPLASH_H
#define STRUCTS_PARTICLES_SPLASH_H

#include "common.h"

/* Particle.data of PARTICLE_SPLASH. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 turn; /* Particle.spin as a float */
    /* 0x14 */ f32 turn_speed;
    /* 0x18 */ f32 *surface_z; /* may be 0 */
} SplashMotion;

#endif /* STRUCTS_PARTICLES_SPLASH_H */
