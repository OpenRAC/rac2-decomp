#ifndef STRUCTS_MOBY_MOBY_INIT_INSTANCE_H
#define STRUCTS_MOBY_MOBY_INIT_INSTANCE_H

#include "common.h"

typedef struct {
    u8 prefix00[0x10];
    u8 frameCount;
    s8 flags;
    u8 triggerCount, unknown13;
    int unknown14, unknown18;
    void *frames[1];
} InitialSequence;

#endif
