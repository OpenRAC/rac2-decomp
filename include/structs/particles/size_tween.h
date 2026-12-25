#ifndef STRUCTS_PARTICLES_SIZE_TWEEN_H
#define STRUCTS_PARTICLES_SIZE_TWEEN_H

#include "common.h"

/* Particle.data of PARTICLE_SIZE_TWEEN: sizes are parts of PARTICLE_SIZE_ONE. */
typedef struct {
    /* 0x00 */ f32 size_start;
    /* 0x04 */ f32 size_end;
    /* 0x08 */ s32 color_start;
    /* 0x0C */ s32 color_end;
    /* 0x10 */ f32 inv_life; /* 1 / its life */
} SizeTween;

#endif /* STRUCTS_PARTICLES_SIZE_TWEEN_H */
