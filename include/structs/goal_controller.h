#ifndef STRUCTS_GOAL_CONTROLLER_H
#define STRUCTS_GOAL_CONTROLLER_H

#include "common.h"
#include "structs/vector.h"

/* A game with two goals: where they are and the score. */

typedef struct {
    Vec4f goals[2];
    unsigned char gap20[0x28];
    char *targets[2];
    unsigned char gap50[0x10];
    int scores[2];
} ControllerOwnerState;

#endif
