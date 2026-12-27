#ifndef PVARS_BREAKABLE_DEBRIS_H
#define PVARS_BREAKABLE_DEBRIS_H

#include "structs/moby_blocks.h"

/*
 * Class 2598.
 * Its update: breakable_debris_update_l01.
 */
typedef struct BreakableDebrisVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ f32 distance;
    /* 0x54 */ f32 frames;
    /* 0x58 */ u8 pad_58[0x8];
} BreakableDebrisVars;

typedef char BreakableDebrisVarsSizeCheck[(sizeof(BreakableDebrisVars) == 0x60) ? 1 : -1];

#endif /* PVARS_BREAKABLE_DEBRIS_H */
