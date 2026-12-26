#ifndef PVARS_BOBBING_PLATFORM_H
#define PVARS_BOBBING_PLATFORM_H

#include "common.h"

/*
 * Class 2927.
 * Its update: bobbing_l11_platform_update.
 */
typedef struct BobbingPlatformVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 unk_20[4];
} BobbingPlatformVars;

typedef char BobbingPlatformVarsSizeCheck[(sizeof(BobbingPlatformVars) == 0x30) ? 1 : -1];

#endif /* PVARS_BOBBING_PLATFORM_H */
