#ifndef STRUCTS_LEVELS_SNIVELAK_TURRET_UPDATE_H
#define STRUCTS_LEVELS_SNIVELAK_TURRET_UPDATE_H

#include "common.h"

typedef struct {
    char pre[0x80];
    float x, y;
    char pad[0x154];
    short timer;
    char pad2[0x15e];
    char *target;
    int active;
    char pad3[0x14ec];
    char *owner;
    char pad4[0xa60];
    int mode;
    char pad5[0x234];
    int flag;
} Global;

#endif
