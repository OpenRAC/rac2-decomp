#ifndef STRUCTS_LEVELS_UPDATE_NOTAK_SCENE_EFFECTS_H
#define STRUCTS_LEVELS_UPDATE_NOTAK_SCENE_EFFECTS_H

#include "common.h"

typedef struct {
    unsigned char pad00[4];
    int mode;
    unsigned char pad08[2];
    unsigned char tint;
    unsigned char frame;
} ParticleTail;

#endif
