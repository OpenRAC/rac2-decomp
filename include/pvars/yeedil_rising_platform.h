#ifndef PVARS_YEEDIL_RISING_PLATFORM_H
#define PVARS_YEEDIL_RISING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4739.
 * Its update: rising_platform_update_l20.
 */
typedef struct YeedilRisingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 start_rotation[4];
    /* 0x80 */ f32 rise;
    /* 0x84 */ f32 move_frames;
    /* 0x88 */ s32 cuboid;
    /* 0x8C */ u32 needs_mission;
    /* 0x90 */ f32 progress;
    /* 0x94 */ u8 pad_94[0xC];
} YeedilRisingPlatformVars;

typedef char YeedilRisingPlatformVarsSizeCheck[(sizeof(YeedilRisingPlatformVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_YEEDIL_RISING_PLATFORM_H */
