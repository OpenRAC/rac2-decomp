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
    /* 0x050 */ u8 pad_050[0x20];
    /* 0x070 */ u32 unk_070;
    /* 0x074 */ u8 pad_074[0x68];
    /* 0x0DC */ u32 unk_0DC;
    /* 0x0E0 */ u8 pad_0E0[0x8];
    /* 0x0E8 */ s32 cuboid_index;
    /* 0x0EC */ s32 extent;
    /* 0x0F0 */ u8 pad_0F0[0x40];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 speed;
    /* 0x138 */ s32 timer;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ u8 pad_144[0x2C];
} TodanoShuttlePlatformVars;

typedef char TodanoShuttlePlatformVarsSizeCheck[(sizeof(TodanoShuttlePlatformVars) == 0x170) ? 1 : -1];

#endif /* PVARS_TODANO_SHUTTLE_PLATFORM_H */
