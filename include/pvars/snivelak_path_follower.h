#ifndef PVARS_SNIVELAK_PATH_FOLLOWER_H
#define PVARS_SNIVELAK_PATH_FOLLOWER_H

#include "structs/moby_blocks.h"

/*
 * Class 4356.
 * Its update: path_l16_follower_update.
 */
typedef struct SnivelakPathFollowerVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 unk_6C;
} SnivelakPathFollowerVars;

typedef char SnivelakPathFollowerVarsSizeCheck[(sizeof(SnivelakPathFollowerVars) == 0x70) ? 1 : -1];

#endif /* PVARS_SNIVELAK_PATH_FOLLOWER_H */
