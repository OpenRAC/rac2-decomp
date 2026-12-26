#ifndef PVARS_FALLING_OBJECT_H
#define PVARS_FALLING_OBJECT_H

#include "structs/moby_blocks.h"

/*
 * Class 2345.
 * Its update: falling_l17_object_update.
 */
typedef struct FallingObjectVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x40];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x4];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x10];
} FallingObjectVars;

typedef char FallingObjectVarsSizeCheck[(sizeof(FallingObjectVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_FALLING_OBJECT_H */
