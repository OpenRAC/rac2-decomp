#ifndef STRUCTS_LEVELS_UPDATE_EASED_MOVER_MOBY_H
#define STRUCTS_LEVELS_UPDATE_EASED_MOVER_MOBY_H

#include "common.h"

typedef struct {
    u8 pad00[0x10];
    float pos[4];
    u8 mode;
    u8 index;
    u8 pad22[2];
    u8 *info;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    struct MoverState *state;
    u8 pad6C[0x2C];
    int timer;
    u8 pad9C[0x20];
    u8 triggered;
    u8 padBD[0x33];
    float rot[4];
} MoverObject;

typedef struct MoverState {
    u8 pad00[0x20];
    float motion[0x10];
    float homePos[4];
    float homeRot[4];
    int target;
    int waitDuration;
    float moveTime;
    int nextWait;
    u8 pad90[4];
    int returnWait;
    int cycles;
    float t;
    int wait;
    int cycleWait;
    int sound;
    u8 tailAC[1];
} MoverState;

#endif
