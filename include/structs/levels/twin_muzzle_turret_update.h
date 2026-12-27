#ifndef STRUCTS_LEVELS_TWIN_MUZZLE_TURRET_UPDATE_H
#define STRUCTS_LEVELS_TWIN_MUZZLE_TURRET_UPDATE_H

#include "common.h"

typedef union {
    struct { float origin[4]; float difference[4]; } aim;
    struct { float angles[4]; float original[4]; } rotation;
} JointScratch;

#endif
