#ifndef PVARS_SWITCH_PLATFORM_QUIET_H
#define PVARS_SWITCH_PLATFORM_QUIET_H

#include "common.h"

/*
 * Class 4662.
 * Its update: switch_platform_quiet_update.
 */
typedef struct SwitchPlatformQuietVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 acceleration;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
} SwitchPlatformQuietVars;

typedef char SwitchPlatformQuietVarsSizeCheck[(sizeof(SwitchPlatformQuietVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SWITCH_PLATFORM_QUIET_H */
