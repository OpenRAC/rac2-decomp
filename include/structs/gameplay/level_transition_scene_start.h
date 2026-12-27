#ifndef STRUCTS_GAMEPLAY_LEVEL_TRANSITION_SCENE_START_H
#define STRUCTS_GAMEPLAY_LEVEL_TRANSITION_SCENE_START_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    Moby *object;
    char pad4[4];
    int field8;
    char padC[20];
    short mode;
    short slot;
    char pad24[6];
    short active;
    char pad2C[64];
    int field6C;
} TransitionContext;

#endif
