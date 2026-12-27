#ifndef STRUCTS_EFFECTS_BEAM_SPAWN_TRAIL_PARTICLES_H
#define STRUCTS_EFFECTS_BEAM_SPAWN_TRAIL_PARTICLES_H

#include "common.h"

typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) V4;

typedef struct {
    s32 f00;
    u8 p04[8];
    s32 f0C;
    V4 v10;
} N;

typedef struct {
    u8 p00[0x10];
    V4 v10;
    u8 p20[0x48];
    N *f68;
    u8 p6C[0x54];
    V4 vC0;
} X;

#endif
