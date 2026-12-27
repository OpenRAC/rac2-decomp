#ifndef STRUCTS_PARTICLE_FLASH_H
#define STRUCTS_PARTICLE_FLASH_H

#include "common.h"

/* The settings of a flash of light. */

typedef struct FlashSpawnState {
    short life;
    short timer;
    short delay;
    short pad06;
    float outer, inner, fade, size;
    int flags, control, kind, red, green, blue, enabled, extra;
} FlashSpawnState;

#endif
