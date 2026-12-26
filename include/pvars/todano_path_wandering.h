#ifndef PVARS_TODANO_PATH_WANDERING_H
#define PVARS_TODANO_PATH_WANDERING_H

#include "structs/moby_blocks.h"

/*
 * Class 4457.
 * Its update: path_wandering_enemy_update.
 */
typedef struct TodanoPathWanderingVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ f32 unk_150[4];
    /* 0x160 */ u8 pad_160[0x18];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x11C];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 cuboid_index;
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ s32 number;
    /* 0x2B4 */ s32 target;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ f32 phase;
    /* 0x2C0 */ s32 timer;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x4];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ u8 pad_2E0[0x80];
    /* 0x360 */ s32 extent;
    /* 0x364 */ u8 pad_364[0xC];
} TodanoPathWanderingVars;

typedef char TodanoPathWanderingVarsSizeCheck[(sizeof(TodanoPathWanderingVars) == 0x370) ? 1 : -1];

#endif /* PVARS_TODANO_PATH_WANDERING_H */
