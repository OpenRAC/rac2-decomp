#ifndef PVARS_PATH_FOLLOWER_AI_H
#define PVARS_PATH_FOLLOWER_AI_H

#include "structs/moby_blocks.h"

/*
 * Class 2492.
 * Its update: UpdatePathFollowerAI.
 */
typedef struct PathFollowerAiVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ f32 unk_150[4];
    /* 0x160 */ u8 pad_160[0x14];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x214];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 extent;
    /* 0x398 */ s32 cuboid_index;
    /* 0x39C */ s32 group;
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 pad_3AC[0x4];
    /* 0x3B0 */ f32 phase;
    /* 0x3B4 */ s16 unk_3B4;
    /* 0x3B6 */ s16 unk_3B6;
    /* 0x3B8 */ u8 pad_3B8[0x8];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 unk_3C4;
    /* 0x3C8 */ u8 pad_3C8[0x8];
} PathFollowerAiVars;

typedef char PathFollowerAiVarsSizeCheck[(sizeof(PathFollowerAiVars) == 0x3D0) ? 1 : -1];

#endif /* PVARS_PATH_FOLLOWER_AI_H */
