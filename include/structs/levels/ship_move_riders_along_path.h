#ifndef STRUCTS_LEVELS_SHIP_MOVE_RIDERS_ALONG_PATH_H
#define STRUCTS_LEVELS_SHIP_MOVE_RIDERS_ALONG_PATH_H

#include "common.h"

typedef struct {
    u8 pad[0xe0];
    f32 pathpos[5];
    u8 *objects[5];
    u8 pad108[0x1a0-0x108];
    f32 target;
    f32 speed;
} ShipMoveRidersState;

#endif
