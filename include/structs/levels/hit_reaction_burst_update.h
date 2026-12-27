#ifndef STRUCTS_LEVELS_HIT_REACTION_BURST_UPDATE_H
#define STRUCTS_LEVELS_HIT_REACTION_BURST_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    int timer;
    float speed, height;
    int handle;
    Vec4 velocity;
} UpdateState;

#endif
