#ifndef PVARS_WATER_H
#define PVARS_WATER_H

#include "common.h"

/*
 * Class 2312 (MOBY_CLASS_WATER).
 * Its update: water_update.
 */
typedef struct WaterVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 extra_splashes;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 slot_index;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 depth;
    /* 0x2C */ u8 pad_2C[0x4];
} WaterVars;

typedef char WaterVarsSizeCheck[(sizeof(WaterVars) == 0x30) ? 1 : -1];

#endif /* PVARS_WATER_H */
