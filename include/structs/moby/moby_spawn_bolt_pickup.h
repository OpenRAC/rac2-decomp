#ifndef STRUCTS_MOBY_MOBY_SPAWN_BOLT_PICKUP_H
#define STRUCTS_MOBY_MOBY_SPAWN_BOLT_PICKUP_H

#include "common.h"
#include "structs/vector.h"

typedef struct BoltVars {
    u8 pad00[0x20];
    Vec4 velocity, spin;
    u8 kind;
    u8 pad41[0xF];
    float angle;
    u8 pad54;
    u8 flags;
    u8 pad56[2];
    float phase;
    u8 pad5c[0xC];
    float startZ;
} BoltVars;

#endif
