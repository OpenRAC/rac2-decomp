#ifndef STRUCTS_VEHICLES_VEHICLE_END_RIDE_H
#define STRUCTS_VEHICLES_VEHICLE_END_RIDE_H

#include "common.h"
#include "structs/vector.h"

typedef union Scratch {
    VecQuad ti;
    struct {
        u8 pad[8];
        f32 scale;
        u8 pad2[4];
    } s;
} Scratch;

#endif
