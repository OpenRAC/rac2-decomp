#ifndef STRUCTS_LEVELS_WATER_SURFACE_UPDATE_H
#define STRUCTS_LEVELS_WATER_SURFACE_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef struct OwnedData {
    char pad0[0x68];
    float f68;
    char pad1[0x120 - 0x6C];
    float f120;
    float f124;
    float f128;
    char pad2[0x130 - 0x12C];
    VecQuad f130;
    VecQuad f140;
} OwnedData;

#endif
