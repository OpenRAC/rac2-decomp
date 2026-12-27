#ifndef STRUCTS_LEVELS_SHIP_UPDATE_ATTACHED_PARTS_H
#define STRUCTS_LEVELS_SHIP_UPDATE_ATTACHED_PARTS_H

#include "common.h"

typedef struct {
    f32 v[4];
} Vec;

typedef struct {
    u8 pad[0x108];
    u8 *children[2];
    f32 angles[2];
} ShipAttachedPartsState;

#endif
