#ifndef PVARS_FLASHING_H
#define PVARS_FLASHING_H

#include "structs/moby_blocks.h"

/*
 * Classes 2167, 2222, 2224.
 * Its update: flashing_update.
 */
typedef struct FlashingVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x3C];
    /* 0x8C */ u32 unk_8C;
} FlashingVars;

typedef char FlashingVarsSizeCheck[(sizeof(FlashingVars) == 0x90) ? 1 : -1];

#endif /* PVARS_FLASHING_H */
