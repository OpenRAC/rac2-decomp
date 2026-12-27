#ifndef STRUCTS_LEVELS_UPDATE_SNIVELAK_STEERING_H
#define STRUCTS_LEVELS_UPDATE_SNIVELAK_STEERING_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    float high, low;
} SteeringLimits;

typedef struct {
    VecQuad position, angles;
    union {
        SteeringLimits bounds;
        VecQuad delta;
    } work;
    SteeringLimits limits;
} SteeringWorkspace;

#endif
