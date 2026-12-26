#ifndef PVARS_SMOLG_FOLLOWER_H
#define PVARS_SMOLG_FOLLOWER_H

#include "structs/moby_blocks.h"

/*
 * Class 4029.
 * Its update: follower_l17_update.
 */
typedef struct SmolgFollowerVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x3C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ s32 sound;
    /* 0xA4 */ u8 pad_A4[0x3C];
} SmolgFollowerVars;

typedef char SmolgFollowerVarsSizeCheck[(sizeof(SmolgFollowerVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_SMOLG_FOLLOWER_H */
