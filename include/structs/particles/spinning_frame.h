#ifndef STRUCTS_PARTICLES_SPINNING_FRAME_H
#define STRUCTS_PARTICLES_SPINNING_FRAME_H

#include "common.h"

/* Particle.data of PARTICLE_SPINNING_FRAME: its update reads only spin_speed. */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 mode; /* below 0: a bigger one */
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 spin_speed; /* only the low byte counts */
    /* 0x1C */ f32 size_part; /* 0.05 or 0.1 of the size */
} SpinningFrame;

#endif /* STRUCTS_PARTICLES_SPINNING_FRAME_H */
