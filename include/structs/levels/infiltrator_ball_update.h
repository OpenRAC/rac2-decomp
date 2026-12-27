#ifndef STRUCTS_LEVELS_INFILTRATOR_BALL_UPDATE_H
#define STRUCTS_LEVELS_INFILTRATOR_BALL_UPDATE_H

#include "common.h"

typedef struct {
    char pad[0x40];
    unsigned char kind;
    char gap[0xF];
    short field50, field52, field54, field56;
    float field58;
    short field5c, field5e, field60, field62, field64, field66, field68, field6a;
    char tail[0x10];
    int sound;
} GrelbinState;

#endif
