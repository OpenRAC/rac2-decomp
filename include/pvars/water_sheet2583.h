#ifndef PVARS_WATER_SHEET2583_H
#define PVARS_WATER_SHEET2583_H

#include "common.h"

/*
 * Class 2583.
 * Its update: UpdateWaterSheet.
 */
typedef struct WaterSheet2583Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x34];
} WaterSheet2583Vars;

typedef char WaterSheet2583VarsSizeCheck[(sizeof(WaterSheet2583Vars) == 0x60) ? 1 : -1];

#endif /* PVARS_WATER_SHEET2583_H */
