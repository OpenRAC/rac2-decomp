#ifndef PVARS_POP_TARGET_H
#define PVARS_POP_TARGET_H

#include "structs/moby_blocks.h"

/*
 * Class 4819.
 * Its update: pop_target_update.
 */
typedef struct PopTargetVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ MobyPush push;
    /* 0xA0 */ s32 wall_path;
    /* 0xA4 */ void *target_moby;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 has_popped;
    /* 0xB0 */ u8 pad_B0[0x10];
} PopTargetVars;

typedef char PopTargetVarsSizeCheck[(sizeof(PopTargetVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_POP_TARGET_H */
