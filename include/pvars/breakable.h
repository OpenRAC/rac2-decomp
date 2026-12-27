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
    /* 0x50 */ ColorFade fade;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ f32 turn_speed;
    /* 0x68 */ u8 pad_68[0x8];
} BreakableVars;

typedef char BreakableVarsSizeCheck[(sizeof(BreakableVars) == 0x70) ? 1 : -1];

#endif /* PVARS_BREAKABLE_H */
