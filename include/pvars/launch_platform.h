#ifndef PVARS_LAUNCH_PLATFORM_H
#define PVARS_LAUNCH_PLATFORM_H

#include "common.h"

/*
 * Class 4588.
 * Its update: launch_platform_update.
 */
typedef struct LaunchPlatformVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s16 initialized;
    /* 0x26 */ u8 pad_26[0xA];
    /* 0x30 */ f32 scale;
    /* 0x34 */ u8 pad_34[0x1C];
    /* 0x50 */ u8 effect[16];
    /* 0x60 */ f32 spin_x;
    /* 0x64 */ f32 spin_y;
    /* 0x68 */ u8 pad_68[0x8];
    /* 0x70 */ s32 start_id;
    /* 0x74 */ s32 stop_id;
    /* 0x78 */ s32 group;
    /* 0x7C */ f32 rest_height;
    /* 0x80 */ f32 vertical_speed;
    /* 0x84 */ s32 spawn_timer;
    /* 0x88 */ s32 sound;
} LaunchPlatformVars;

#endif /* PVARS_LAUNCH_PLATFORM_H */
