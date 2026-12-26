#ifndef PVARS_EASED_PLATFORM_H
#define PVARS_EASED_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4687.
 * Its update: eased_platform_update.
 */
typedef struct EasedPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 start_rotation[4];
    /* 0x80 */ s32 target_cuboid;
    /* 0x84 */ f32 move_frames;
    /* 0x88 */ f32 progress;
    /* 0x8C */ s32 needed_flag;
    /* 0x90 */ u8 uses_flag;
    /* 0x91 */ u8 pad_91[0x1];
    /* 0x92 */ u8 uses_mission;
    /* 0x93 */ u8 uses_switch;
    /* 0x94 */ s32 switch_moby;
    /* 0x98 */ s32 region;
    /* 0x9C */ u8 pad_9C[0x4];
} EasedPlatformVars;

typedef char EasedPlatformVarsSizeCheck[(sizeof(EasedPlatformVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_EASED_PLATFORM_H */
