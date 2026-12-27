#ifndef STRUCTS_MOBY_MOBY_START_DROP_H
#define STRUCTS_MOBY_MOBY_START_DROP_H

#include "common.h"

typedef struct {
    u8 q[8];
    f32 height;
    u8 pad0C[4];
    s32 drop;
    s32 state;
} MobyStartDropVars;

#endif
