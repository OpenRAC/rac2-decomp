#ifndef PVARS_MAKTAR_NEBULA_SWING_PLATFORM_H
#define PVARS_MAKTAR_NEBULA_SWING_PLATFORM_H

#include "common.h"

/*
 * Class 2736.
 * Its update: swing_platform_update.
 */
typedef struct MaktarNebulaSwingPlatformVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 *unk_28;
    /* 0x2C */ s32 sound;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ u8 pad_50[0x10];
} MaktarNebulaSwingPlatformVars;

typedef char MaktarNebulaSwingPlatformVarsSizeCheck[(sizeof(MaktarNebulaSwingPlatformVars) == 0x60) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_SWING_PLATFORM_H */
