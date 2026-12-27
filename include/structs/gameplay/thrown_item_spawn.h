#ifndef STRUCTS_GAMEPLAY_THROWN_ITEM_SPAWN_H
#define STRUCTS_GAMEPLAY_THROWN_ITEM_SPAWN_H

#include "common.h"

typedef struct {
    char pad0[0x30];
    int owner;
    short pad34;
    short x36;
    float x38;
    float x3C;
    char pad40[0x1C];
    int x5C;
    float x60;
    float x64;
    int x68;
    float x6C;
    float x70;
    int x74;
    int x78;
} ThrownItemVars;

#endif
