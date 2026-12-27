#ifndef STRUCTS_LEVELS_EXPANDING_RING_BLAST_UPDATE_H
#define STRUCTS_LEVELS_EXPANDING_RING_BLAST_UPDATE_H

#include "common.h"

typedef struct {
    u8 pad00[0x34];
    u8 damage;
    u8 pad35[0x1b];
    Vec4A origin;
    f32 heightSpeed;
    f32 angularSpeed;
    s32 timer;
    f32 radius;
    f32 age;
} ExpandingRingBlastVars;

#endif
