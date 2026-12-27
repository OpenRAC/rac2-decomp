#ifndef STRUCTS_LEVELS_ENDAKO_BOSS_UPDATE_H
#define STRUCTS_LEVELS_ENDAKO_BOSS_UPDATE_H

#include "common.h"

typedef struct {
    u8 pad[0x80];
    int paths[3], activation[2], trigger, ready[2];
    u8 padA0[0x2A0-0xA0];
    float angles[4];
    u8 pad2B0[0x2E8-0x2B0];
    float blend[4], target[2];
} AttackState;

#endif
