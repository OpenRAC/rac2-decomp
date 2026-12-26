#ifndef PVARS_THROWN_BURST_H
#define PVARS_THROWN_BURST_H

#include "common.h"

/*
 * Class 3031.
 * Its update: falling_l04_debris_update_2, thrown_burst_projectile_update.
 */
typedef struct ThrownBurstVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 timer;
    /* 0x48 */ s32 player;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} ThrownBurstVars;

#endif /* PVARS_THROWN_BURST_H */
