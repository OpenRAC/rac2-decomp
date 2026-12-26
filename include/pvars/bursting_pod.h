#ifndef PVARS_BURSTING_POD_H
#define PVARS_BURSTING_POD_H

#include "structs/moby_blocks.h"

/*
 * Class 2842.
 * Its update: bursting_pod_update.
 */
typedef struct BurstingPodVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x1C];
    /* 0x6C */ s32 last_stage;
    /* 0x70 */ u8 pad_70[0x10];
} BurstingPodVars;

typedef char BurstingPodVarsSizeCheck[(sizeof(BurstingPodVars) == 0x80) ? 1 : -1];

#endif /* PVARS_BURSTING_POD_H */
