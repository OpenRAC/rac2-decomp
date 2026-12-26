#ifndef PVARS_GRAVITY_BOMB_LAUNCHER_H
#define PVARS_GRAVITY_BOMB_LAUNCHER_H

#include "common.h"

/*
 * Class 3299 (MOBY_CLASS_GRAVITY_BOMB).
 * Its update: gravity_bomb_launcher_update.
 */
typedef struct GravityBombLauncherVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 will_hit;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 rumble;
} GravityBombLauncherVars;

#endif /* PVARS_GRAVITY_BOMB_LAUNCHER_H */
