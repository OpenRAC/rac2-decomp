#ifndef PVARS_FALLING_BREAKABLE_H
#define PVARS_FALLING_BREAKABLE_H

#include "structs/moby_blocks.h"

/*
 * Classes 2336, 2337.
 * Its update: falling_breakable_update.
 */
typedef struct FallingBreakableVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x40];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x20];
} FallingBreakableVars;

typedef char FallingBreakableVarsSizeCheck[(sizeof(FallingBreakableVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_FALLING_BREAKABLE_H */
