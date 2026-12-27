#ifndef PVARS_SIMPLE_PLATFORM_H
#define PVARS_SIMPLE_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 3632.
 * Its update: platform_update.
 */
typedef struct SimplePlatformVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MobyPush push;
    /* 0x0A0 */ MobyRide ride;
    /* 0x0E0 */ s32 extent;
    /* 0x0E4 */ u8 pad_0E4[0x4];
    /* 0x0E8 */ s32 linked_moby;
    /* 0x0EC */ s32 cuboid_index;
    /* 0x0F0 */ u8 pad_0F0[0x40];
} SimplePlatformVars;

typedef char SimplePlatformVarsSizeCheck[(sizeof(SimplePlatformVars) == 0x130) ? 1 : -1];

#endif /* PVARS_SIMPLE_PLATFORM_H */
