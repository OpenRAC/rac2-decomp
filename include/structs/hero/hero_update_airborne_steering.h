#ifndef STRUCTS_HERO_HERO_UPDATE_AIRBORNE_STEERING_H
#define STRUCTS_HERO_HERO_UPDATE_AIRBORNE_STEERING_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    Vec4 direction;
} HopSavedState;

#endif
