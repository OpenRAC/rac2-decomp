#ifndef PVARS_TODANO_SHUTTLE_PLATFORM_H
#define PVARS_TODANO_SHUTTLE_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Classes 4036, 4037.
 * Its update: UpdateTodanoShuttlePlatform.
 */
typedef struct TodanoShuttlePlatformVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MobyPush push;
    /* 0x0A0 */ MobyRide ride;
    /* 0x0E0 */ s32 node_ids[2];
    /* 0x0E8 */ s32 cuboid_index;
    /* 0x0EC */ s32 extent;
    /* 0x0F0 */ u8 pad_0F0[0x40];
    /* 0x130 */ f32 direction;
    /* 0x134 */ f32 speed;
    /* 0x138 */ s32 timer;
    /* 0x13C */ f32 acceleration;
    /* 0x140 */ f32 braking;
    /* 0x144 */ u8 pad_144[0x2C];
} TodanoShuttlePlatformVars;

typedef char TodanoShuttlePlatformVarsSizeCheck[(sizeof(TodanoShuttlePlatformVars) == 0x170) ? 1 : -1];

#endif /* PVARS_TODANO_SHUTTLE_PLATFORM_H */
