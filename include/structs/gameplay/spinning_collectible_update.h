#ifndef STRUCTS_GAMEPLAY_SPINNING_COLLECTIBLE_UPDATE_H
#define STRUCTS_GAMEPLAY_SPINNING_COLLECTIBLE_UPDATE_H

#include "common.h"

typedef union {
    float f[0x40];
    int i[0x40];
    s16 h[0x80];
    u16 uh[0x80];
} Fields;

#endif
