#ifndef PVARS_DAMOSEL_SLIDING_PLATFORM_H
#define PVARS_DAMOSEL_SLIDING_PLATFORM_H

#include "common.h"

/*
 * Class 4433.
 * Its update: sliding_l18_platform_update.
 */
typedef struct DamoselSlidingPlatformVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 step[4];
    /* 0x20 */ s32 frames;
    /* 0x24 */ s32 linked_moby;
    /* 0x28 */ s32 is_moving;
    /* 0x2C */ u8 pad_2C[0x4];
} DamoselSlidingPlatformVars;

typedef char DamoselSlidingPlatformVarsSizeCheck[(sizeof(DamoselSlidingPlatformVars) == 0x30) ? 1 : -1];

#endif /* PVARS_DAMOSEL_SLIDING_PLATFORM_H */
