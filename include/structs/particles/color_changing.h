#ifndef STRUCTS_PARTICLES_COLOR_CHANGING_H
#define STRUCTS_PARTICLES_COLOR_CHANGING_H

#include "common.h"

/* Particle.data of PARTICLE_COLOR_CHANGING: Speeds and scales are in 1/128, sizes in 1/128 of 210000. */
typedef struct {
    f32 velocity[3]; /* only its direction is used */
    u8 gray_alpha; /* low 4 bits: the gray it ends in; high 4 bits: of its alpha */
    u8 fading_spin; /* low 4 bits: not 0 in its short second life; high 4 bits: turn each frame */
    u8 life;
    u8 drift_scale;
    f32 drift[3]; /* a second velocity */
    u8 speed_start;
    u8 speed_end;
    u8 size_start;
    u8 size_end;
} ColorChanging;

#endif /* STRUCTS_PARTICLES_COLOR_CHANGING_H */
