#ifndef STRUCTS_LEVELS_UPDATE_PRISON_ENERGY_FIELD_H
#define STRUCTS_LEVELS_UPDATE_PRISON_ENERGY_FIELD_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    char pad00[0x5C];
    int flags;
    int proximity;
    int contact;
    int mobIndex;
    Moby *linked;
    int openTime;
    int activeTime;
    int closeTime;
    int timer;
    int requested;
    int color;
    int emitTimer;
} FieldState;

typedef struct {
    char pad00[0x10];
    float position[4];
    unsigned char state;
    char pad21[3];
    char *model;
    char pad28[9];
    unsigned char active;
    char pad32[2];
    unsigned short flags;
    char pad36[0x32];
    FieldState *data;
    char pad6C[0xC];
    int color;
    char pad7C[0x1C];
    int animation;
} FieldMob;

#endif
