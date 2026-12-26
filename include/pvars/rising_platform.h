#ifndef PVARS_RISING_PLATFORM_H
#define PVARS_RISING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 2121.
 * Its update: rising_l06_platform_update.
 */
typedef struct RisingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 wait_frames;
    /* 0x64 */ s32 velocity;
    /* 0x68 */ f32 rise_height;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ s32 start_wait;
    /* 0x78 */ s32 start_hold;
    /* 0x7C */ s32 hold_frames;
    /* 0x80 */ f32 goal[4];
    /* 0x90 */ f32 home[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ s32 handle;
    /* 0xB4 */ u8 pad_B4[0xC];
} RisingPlatformVars;

typedef char RisingPlatformVarsSizeCheck[(sizeof(RisingPlatformVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_RISING_PLATFORM_H */
