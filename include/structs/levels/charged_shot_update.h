#ifndef STRUCTS_LEVELS_CHARGED_SHOT_UPDATE_H
#define STRUCTS_LEVELS_CHARGED_SHOT_UPDATE_H

#include "common.h"

typedef struct {
    char prefix[0x10];
    float inverse;
    char gap[2];
    short kind;
    int color;
} ParticleTail;

#endif
