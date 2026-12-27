#ifndef PVARS_BOBBING_PLATFORM_H
#define PVARS_BOBBING_PLATFORM_H

#include "common.h"

/*
 * Class 2927.
 * Its update: bobbing_platform_update_l11.
 */
typedef struct BobbingPlatformVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 pause_phase;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 position[4];
} BobbingPlatformVars;

typedef char BobbingPlatformVarsSizeCheck[(sizeof(BobbingPlatformVars) == 0x30) ? 1 : -1];

#endif /* PVARS_BOBBING_PLATFORM_H */
