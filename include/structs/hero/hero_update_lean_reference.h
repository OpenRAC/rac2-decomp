#ifndef STRUCTS_HERO_HERO_UPDATE_LEAN_REFERENCE_H
#define STRUCTS_HERO_HERO_UPDATE_LEAN_REFERENCE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    int a;
    int b;
    float c;
    float d;
} WordVec;

typedef struct {
    u8 pad000[0x80];
    u8 area080[0x218 - 0x80];
    short h218;
    u8 pad21a[0x2a0 - 0x21a];
    VecQuad q2A0;
    u8 pad2b0[0x2c0 - 0x2b0];
    u8 area2C0[0x31c - 0x2c0];
    float f31C;
    u8 pad320[0x34e - 0x320];
    short h34E;
    u8 pad350[0x22c3 - 0x350];
    u8 b22C3;
} ResidentState;

#endif
