#ifndef PVARS_WATER_PATCH_H
#define PVARS_WATER_PATCH_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 4685.
 * Its update: water_patch_update.
 */
typedef struct WaterPatchVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 extra_splashes;
    /* 0x14 */ u8 enable;
    /* 0x15 */ u8 pad_15[0x3];
    /* 0x18 */ s32 slot_index;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 depth;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ struct Moby *children[4];
} WaterPatchVars;

typedef char WaterPatchVarsSizeCheck[(sizeof(WaterPatchVars) == 0x40) ? 1 : -1];

#endif /* PVARS_WATER_PATCH_H */
