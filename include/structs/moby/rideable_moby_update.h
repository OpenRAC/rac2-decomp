#ifndef STRUCTS_MOBY_RIDEABLE_MOBY_UPDATE_H
#define STRUCTS_MOBY_RIDEABLE_MOBY_UPDATE_H

#include "common.h"

typedef struct {
    u8 b[0x400];
} RideableMobyBlock;

typedef struct {
    u8 pad[0xA];
    u16 index;
    u8 tail[4];
} Row16;

#endif
