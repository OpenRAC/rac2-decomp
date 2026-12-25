#ifndef STRUCTS_PARTICLES_COLOR_PACKED_H
#define STRUCTS_PARTICLES_COLOR_PACKED_H

#include "common.h"

/* Particle.data of PARTICLE_COLOR_PACKED: a cloud that drifts, slows down and fades out. */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 up_speed; /* added to the velocity each frame, along the hero's up direction */
    /* 0x10 */ u8 spin_speed;
    /* 0x11 */ u8 red;
    /* 0x12 */ u8 green;
    /* 0x13 */ u8 blue;
    /* 0x14 */ f32 size_step;
    /* 0x18 */ f32 velocity_scale; /* each frame */
    /* 0x1C */ s16 life; /* what the timer started with */
    /* 0x1E */ s16 max_alpha;
} DriftingCloud;

#endif /* STRUCTS_PARTICLES_COLOR_PACKED_H */
