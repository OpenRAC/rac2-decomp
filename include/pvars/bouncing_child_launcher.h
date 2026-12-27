#ifndef PVARS_BOUNCING_CHILD_LAUNCHER_H
#define PVARS_BOUNCING_CHILD_LAUNCHER_H

#include "common.h"

/*
 * Class 4440.
 * Its update: UpdateBouncingChildLauncher.
 */
typedef struct BouncingChildLauncherVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 initialized;
    /* 0x26 */ u8 pad_26[0xA];
    /* 0x30 */ f32 scale;
    /* 0x34 */ u8 pad_34[0x1C];
    /* 0x50 */ f32 transform[4];
    /* 0x60 */ f32 turn_x;
    /* 0x64 */ f32 turn_y;
    /* 0x68 */ u8 pad_68[0x8];
    /* 0x70 */ s32 start_region;
    /* 0x74 */ s32 fire_region;
    /* 0x78 */ s32 child_id;
    /* 0x7C */ f32 base_z;
    /* 0x80 */ f32 velocity_z;
    /* 0x84 */ s32 fire_timer;
} BouncingChildLauncherVars;

#endif /* PVARS_BOUNCING_CHILD_LAUNCHER_H */
