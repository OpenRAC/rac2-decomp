#ifndef PVARS_WATER_SHEET2583_H
#define PVARS_WATER_SHEET2583_H

#include "common.h"

/*
 * Class 2583.
 * Its update: UpdateWaterSheet.
 */
typedef struct WaterSheet2583Vars {
    /* 0x00 */ s32 color_a;
    /* 0x04 */ s32 color_b;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 color_c;
    /* 0x10 */ s32 color_d;
    /* 0x14 */ f32 base_height;
    /* 0x18 */ f32 wave_size;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 lowest_camera_z;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x14];
    /* 0x40 */ s32 regions[8];
} WaterSheet2583Vars;

typedef char WaterSheet2583VarsSizeCheck[(sizeof(WaterSheet2583Vars) == 0x60) ? 1 : -1];

#endif /* PVARS_WATER_SHEET2583_H */
