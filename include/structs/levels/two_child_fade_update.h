#ifndef STRUCTS_LEVELS_TWO_CHILD_FADE_UPDATE_H
#define STRUCTS_LEVELS_TWO_CHILD_FADE_UPDATE_H

#include "common.h"

typedef struct {
    int child[2];
    int color[2];
    float step;
    int sound;
} DamoselController;

typedef struct DamoselObject {
    u8 pad00[0x10];
    float position[4];
    u8 state, pad21[2], alpha;
    u8 *config;
    u8 pad28[9], enabled, pad32[2];
    u16 flags;
    u8 pad36[0x32];
    void *data;
    u8 pad6c[0x2a];
    u16 timer;
    int animation;
    u8 pad9c[0x20], command, padbd[0x37];
    float angle;
    u8 padf8[8];
} DamoselObject;

#endif
