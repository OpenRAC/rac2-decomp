#ifndef PVARS_TETHER_H
#define PVARS_TETHER_H

#include "common.h"

struct Moby;

/*
 * Class 2726.
 * Its update: tether_update.
 */
typedef struct TetherVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ f32 start[4];
    /* 0x30 */ f32 end[4];
    /* 0x40 */ f32 turn_speed;
    /* 0x44 */ f32 radius;
    /* 0x48 */ f32 yaw_goal;
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ struct Moby *effect_moby;
    /* 0x58 */ s32 sound;
    /* 0x5C */ u8 pad_5C[0x4];
} TetherVars;

typedef char TetherVarsSizeCheck[(sizeof(TetherVars) == 0x60) ? 1 : -1];

#endif /* PVARS_TETHER_H */
