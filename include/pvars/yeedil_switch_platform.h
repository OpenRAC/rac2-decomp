#ifndef PVARS_YEEDIL_SWITCH_PLATFORM_H
#define PVARS_YEEDIL_SWITCH_PLATFORM_H

#include "common.h"

enum YeedilSwitchPlatformState {
    YEEDIL_SWITCH_PLATFORM_WAITS_FOR_MISSION = 1,
    YEEDIL_SWITCH_PLATFORM_SLIDES_OUT = 2,
    YEEDIL_SWITCH_PLATFORM_WAITS_FOR_SWITCH = 3,
    YEEDIL_SWITCH_PLATFORM_SLIDES_BACK = 4
};

/*
 * Class 4591.
 * Its update: switch_platform_update.
 */
typedef struct YeedilSwitchPlatformVars {
    /* 0x00 */ f32 distance;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 acceleration;
    /* 0x0C */ f32 slide_acceleration;
    /* 0x10 */ f32 start_x;
    /* 0x14 */ s32 velocity;
    /* 0x18 */ u8 pad_18[0x8];
} YeedilSwitchPlatformVars;

typedef char YeedilSwitchPlatformVarsSizeCheck[(sizeof(YeedilSwitchPlatformVars) == 0x20) ? 1 : -1];

#endif /* PVARS_YEEDIL_SWITCH_PLATFORM_H */
