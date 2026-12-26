#ifndef PVARS_WATER_RAFT_H
#define PVARS_WATER_RAFT_H

#include "structs/moby_blocks.h"

/*
 * Class 2823.
 * Its update: water_raft_update.
 */
typedef struct WaterRaftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 rotation_b[4];
    /* 0x70 */ u8 pad_70[0x10];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x10];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0xC];
} WaterRaftVars;

typedef char WaterRaftVarsSizeCheck[(sizeof(WaterRaftVars) == 0xB0) ? 1 : -1];

#endif /* PVARS_WATER_RAFT_H */
