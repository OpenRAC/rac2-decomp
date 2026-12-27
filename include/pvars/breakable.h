#ifndef PVARS_BREAKABLE_H
#define PVARS_BREAKABLE_H

#include "structs/moby_blocks.h"

/*
 * Class 4816.
 * Its update: breakable_update_l08.
 */
typedef struct BreakableVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x4];
    /* 0x54 */ u8 color;
    /* 0x55 */ u8 color_2;
    /* 0x56 */ u8 color_3;
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 pad_5A[0xA];
    /* 0x64 */ f32 turn_speed;
    /* 0x68 */ u8 pad_68[0x8];
} BreakableVars;

typedef char BreakableVarsSizeCheck[(sizeof(BreakableVars) == 0x70) ? 1 : -1];

#endif /* PVARS_BREAKABLE_H */
