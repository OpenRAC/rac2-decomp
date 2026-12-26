#ifndef PVARS_TETHER_H
#define PVARS_TETHER_H

#include "common.h"

/*
 * Class 2726.
 * Its update: tether_update.
 */
typedef struct TetherVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x20];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 radius;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x8];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ s32 sound;
    /* 0x5C */ u8 pad_5C[0x4];
} TetherVars;

typedef char TetherVarsSizeCheck[(sizeof(TetherVars) == 0x60) ? 1 : -1];

#endif /* PVARS_TETHER_H */
