#ifndef STRUCTS_GAMEPLAY_THERMANATOR_UPDATE_H
#define STRUCTS_GAMEPLAY_THERMANATOR_UPDATE_H

#include "common.h"

typedef struct TargetVars {
    char pad0[0x14];
    u8 reverse;
    u8 maximum;
    s16 disabled;
} TargetVars;

#endif
