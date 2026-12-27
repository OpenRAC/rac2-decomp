#ifndef PVARS_BURSTING_POD_H
#define PVARS_BURSTING_POD_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum BurstingPodState {
    BURSTING_POD_WAITS = 1,
    BURSTING_POD_BURSTS = 2
};

/*
 * Class 2842.
 * Its update: bursting_pod_update.
 */
typedef struct BurstingPodVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ s32 kind;
    /* 0x54 */ s32 parent_index;
    /* 0x58 */ s32 hit_index;
    /* 0x5C */ s32 child_index;
    /* 0x60 */ s32 persistent;
    /* 0x64 */ s32 link_index;
    /* 0x68 */ s32 link_count;
    /* 0x6C */ s32 last_stage;
    /* 0x70 */ s32 sound_index;
    /* 0x74 */ u8 pad_74[0xC];
} BurstingPodVars;

typedef char BurstingPodVarsSizeCheck[(sizeof(BurstingPodVars) == 0x80) ? 1 : -1];

#endif /* PVARS_BURSTING_POD_H */
