#ifndef PVARS_WATER_PATCH_H
#define PVARS_WATER_PATCH_H

#include "common.h"

/*
 * Class 4685.
 * Its update: water_patch_update.
 */
typedef struct WaterPatchVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 enable;
    /* 0x15 */ u8 pad_15[0x3];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x14];
} WaterPatchVars;

typedef char WaterPatchVarsSizeCheck[(sizeof(WaterPatchVars) == 0x40) ? 1 : -1];

#endif /* PVARS_WATER_PATCH_H */
