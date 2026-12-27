#ifndef STRUCTS_GAMEPLAY_RARITANIUM_PICKUP_UPDATE_H
#define STRUCTS_GAMEPLAY_RARITANIUM_PICKUP_UPDATE_H

#include "common.h"

typedef struct {
    int duration;
    int timer;
    float progress;
} PickupState;

typedef struct {
    u8 p[0x8e];
    short lock;
} VData;

#endif
