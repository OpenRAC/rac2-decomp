#ifndef STRUCTS_GAMEPLAY_TARGET_LOCK_ON_UPDATE_H
#define STRUCTS_GAMEPLAY_TARGET_LOCK_ON_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    unsigned char *target;
    short targetId, delay;
    union { int bits; float value; } height;
    unsigned char *candidate;
    int timer, special, mode;
    unsigned char pad1c[4];
    Vec4 origin, direction;
    union { int bits; float value; } charge;
    int charge2, held, handle;
} AimState;

#endif
