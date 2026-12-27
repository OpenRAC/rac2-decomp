#ifndef STRUCTS_MOBY_MOBY_UPDATE_SWAY_H
#define STRUCTS_MOBY_MOBY_UPDATE_SWAY_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    VecQuad anchor;
    VecQuad offset;
    VecQuad rotation;
    float position[3];
    float velocity[3];
    float spring[3];
    float damping[3];
    float limit[3];
    float scale[3];
    float kick[3];
    float phase[3];
    float speed[3];
    float amplitude[3];
    int unused;
    int timer;
} Sway;

#endif
