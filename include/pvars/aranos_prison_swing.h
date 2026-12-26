#ifndef PVARS_ARANOS_PRISON_SWING_H
#define PVARS_ARANOS_PRISON_SWING_H

#include "structs/moby_blocks.h"

/*
 * Class 3917.
 * Its update: swing_update.
 */
typedef struct AranosPrisonSwingVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x8];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 angle;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x8];
} AranosPrisonSwingVars;

typedef char AranosPrisonSwingVarsSizeCheck[(sizeof(AranosPrisonSwingVars) == 0x90) ? 1 : -1];

#endif /* PVARS_ARANOS_PRISON_SWING_H */
