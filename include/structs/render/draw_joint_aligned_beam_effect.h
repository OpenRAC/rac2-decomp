#ifndef STRUCTS_RENDER_DRAW_JOINT_ALIGNED_BEAM_EFFECT_H
#define STRUCTS_RENDER_DRAW_JOINT_ALIGNED_BEAM_EFFECT_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    int a, b;
} Ids;

typedef struct Data {
    int f0;
    int f4;
    Moby *child;
    char padC[0x14];
    float f20;
    char pad24[8];
    float f2C;
} Data;

#endif
