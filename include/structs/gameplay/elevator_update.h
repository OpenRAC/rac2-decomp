#ifndef STRUCTS_GAMEPLAY_ELEVATOR_UPDATE_H
#define STRUCTS_GAMEPLAY_ELEVATOR_UPDATE_H

#include "common.h"

typedef struct LiftData {
    char pad0[0x60];
    int waypoint;
    char pad64[4];
    int direction;
    float velocity;
    float origin[4];
    int sound;
    int latched;
} LiftData;

#endif
