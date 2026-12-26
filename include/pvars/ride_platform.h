#ifndef PVARS_RIDE_PLATFORM_H
#define PVARS_RIDE_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 2338.
 * Its update: UpdateRidePlatform.
 */
typedef struct RidePlatformVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x40];
    /* 0x090 */ f32 speed_squared;
    /* 0x094 */ s32 unk_094;
    /* 0x098 */ f32 unk_098;
    /* 0x09C */ u8 pad_09C[0x8C];
    /* 0x128 */ s32 path_ref;
    /* 0x12C */ f32 base_height;
    /* 0x130 */ u8 pad_130[0xB0];
} RidePlatformVars;

typedef char RidePlatformVarsSizeCheck[(sizeof(RidePlatformVars) == 0x1E0) ? 1 : -1];

#endif /* PVARS_RIDE_PLATFORM_H */
