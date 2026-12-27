#ifndef STRUCTS_LEVELS_UPDATE_ARANOS_VERTICAL_LIFT_H
#define STRUCTS_LEVELS_UPDATE_ARANOS_VERTICAL_LIFT_H

#include "common.h"
#include "structs/cam_override.h"
#include "structs/vector.h"

typedef struct {
    char pad[0x140];
    Vec4 from, to;
    char gap[0x30];
    char *camera;
} LiftCamera;

typedef struct {
    char head[0x20], transform[0x3C];
    int flags;
    Vec4 home;
    char gap[0x10];
    int direction, counter, sound;
    float endpoint;
    int initialDirection;
    float target, otherTarget;
    CamOverride *camera;
    char *child;
    int release;
    float phase, velocity;
    int trigger;
} LiftContext;

#endif
