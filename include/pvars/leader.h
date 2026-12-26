#ifndef PVARS_LEADER_H
#define PVARS_LEADER_H

#include "structs/moby_blocks.h"

/*
 * Class 3806.
 * Its update: leader_update.
 */
typedef struct LeaderVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ BreakableParts parts;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ f32 target[4];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ u8 pad_90[0x50];
} LeaderVars;

typedef char LeaderVarsSizeCheck[(sizeof(LeaderVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_LEADER_H */
