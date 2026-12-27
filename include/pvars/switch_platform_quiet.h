#ifndef PVARS_SWITCH_PLATFORM_QUIET_H
#define PVARS_SWITCH_PLATFORM_QUIET_H

#include "common.h"

enum QuietSwitchPlatformState {
    QUIET_SWITCH_PLATFORM_WAITS_FOR_MISSION = 1,
    QUIET_SWITCH_PLATFORM_SLIDES_OUT = 2,
    QUIET_SWITCH_PLATFORM_WAITS_FOR_SWITCH = 3,
    QUIET_SWITCH_PLATFORM_SLIDES_BACK = 4
};

/*
 * Class 4662.
 * Its update: switch_platform_quiet_update.
 */
typedef struct SwitchPlatformQuietVars {
    /* 0x00 */ f32 distance;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 acceleration;
    /* 0x0C */ f32 slide_acceleration;
    /* 0x10 */ f32 start_x;
    /* 0x14 */ s32 velocity;
    /* 0x18 */ u8 pad_18[0x8];
} SwitchPlatformQuietVars;

typedef char SwitchPlatformQuietVarsSizeCheck[(sizeof(SwitchPlatformQuietVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SWITCH_PLATFORM_QUIET_H */
