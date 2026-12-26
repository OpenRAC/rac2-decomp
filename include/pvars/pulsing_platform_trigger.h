#ifndef PVARS_PULSING_PLATFORM_TRIGGER_H
#define PVARS_PULSING_PLATFORM_TRIGGER_H

#include "common.h"

/*
 * Class 2923.
 * Its update: pulsing_platform_trigger_update.
 */
typedef struct PulsingPlatformTriggerVars {
    /* 0x00 */ s32 has_target;
    /* 0x04 */ f32 start_delay;
    /* 0x08 */ s32 target_index;
    /* 0x0C */ f32 wave_phase;
    /* 0x10 */ s32 phase;
    /* 0x14 */ s32 first_group;
    /* 0x18 */ s32 second_group;
    /* 0x1C */ s32 was_triggered;
    /* 0x20 */ f32 home[4];
    /* 0x30 */ s32 handle;
    /* 0x34 */ u8 pad_34[0xC];
} PulsingPlatformTriggerVars;

typedef char PulsingPlatformTriggerVarsSizeCheck[(sizeof(PulsingPlatformTriggerVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PULSING_PLATFORM_TRIGGER_H */
