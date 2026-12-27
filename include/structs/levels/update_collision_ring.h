#ifndef STRUCTS_LEVELS_UPDATE_COLLISION_RING_H
#define STRUCTS_LEVELS_UPDATE_COLLISION_RING_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    Vec4 direction;
    u8 *owner;
    s32 flags;
    u8 type, count;
    u16 classId;
    f32 amount;
    s32 mode;
    f32 extra;
} Query;

#endif
