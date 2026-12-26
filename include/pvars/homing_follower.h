#ifndef PVARS_HOMING_FOLLOWER_H
#define PVARS_HOMING_FOLLOWER_H

#include "structs/moby_blocks.h"

/*
 * Class 4945.
 * Its update: homing_follower_update.
 */
typedef struct HomingFollowerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x10];
    /* 0x030 */ f32 unk_030[4];
    /* 0x040 */ u8 pad_040[0x1C];
    /* 0x05C */ u32 unk_05C;
    /* 0x060 */ u8 pad_060[0x80];
    /* 0x0E0 */ s32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0x1C];
} HomingFollowerVars;

typedef char HomingFollowerVarsSizeCheck[(sizeof(HomingFollowerVars) == 0x100) ? 1 : -1];

#endif /* PVARS_HOMING_FOLLOWER_H */
