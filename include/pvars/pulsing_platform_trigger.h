#ifndef PVARS_PULSING_PLATFORM_TRIGGER_H
#define PVARS_PULSING_PLATFORM_TRIGGER_H

#include "common.h"

/*
 * Class 2923.
 * Its update: pulsing_platform_trigger_update.
 */
typedef struct PulsingPlatformTriggerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 handle;
    /* 0x34 */ u8 pad_34[0xC];
} PulsingPlatformTriggerVars;

typedef char PulsingPlatformTriggerVarsSizeCheck[(sizeof(PulsingPlatformTriggerVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PULSING_PLATFORM_TRIGGER_H */
