#ifndef STRUCTS_PARTICLES_SIZE_ALPHA_TWEEN_H
#define STRUCTS_PARTICLES_SIZE_ALPHA_TWEEN_H

#include "common.h"

/* Particle.data of PARTICLE_SIZE_ALPHA_TWEEN: a light that falls and goes from one size to another. */
typedef struct {
    /* 0x00 */ f32 end_size;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ s16 life; /* what the timer started with */
    /* 0x0A */ u8 spin_speed;
    /* 0x0B */ u8 max_alpha;
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ f32 gravity;
} SizeAlphaTween;

#endif /* STRUCTS_PARTICLES_SIZE_ALPHA_TWEEN_H */
