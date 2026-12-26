#ifndef PVARS_SNIVELAK_PATH_FOLLOWER_H
#define PVARS_SNIVELAK_PATH_FOLLOWER_H

#include "structs/moby_blocks.h"

/*
 * Class 4356.
 * Its update: path_l16_follower_update.
 */
typedef struct SnivelakPathFollowerVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 path;
    /* 0x64 */ s32 wait_frames;
    /* 0x68 */ f32 speed;
    /* 0x6C */ s32 path_point;
} SnivelakPathFollowerVars;

typedef char SnivelakPathFollowerVarsSizeCheck[(sizeof(SnivelakPathFollowerVars) == 0x70) ? 1 : -1];

#endif /* PVARS_SNIVELAK_PATH_FOLLOWER_H */
