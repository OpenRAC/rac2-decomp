#ifndef STRUCTS_GAMEPLAY_BARRIER_PIECES_UPDATE_H
#define STRUCTS_GAMEPLAY_BARRIER_PIECES_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    VecQuad basis;
    int group;
    s16 count, second_group;
    u8 *children[14];
    u8 *converted[14];
} ControllerPrefix;

#endif
