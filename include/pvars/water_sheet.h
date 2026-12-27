#ifndef PVARS_WATER_SHEET_H
#define PVARS_WATER_SHEET_H

#include "common.h"

/*
 * Class 4789.
 * Its update: water_sheet_update.
 */
typedef struct WaterSheetVars {
    /* 0x00 */ s32 strip_start_color;
    /* 0x04 */ s32 strip_end_color;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 grid_inner_color;
    /* 0x10 */ s32 grid_outer_color;
    /* 0x14 */ f32 base_height;
    /* 0x18 */ f32 wave_size;
    /* 0x1C */ s32 texture_offset;
    /* 0x20 */ f32 lowest_camera_z;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 far_distance;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ s32 needed_limit;
    /* 0x34 */ f32 wave_height;
    /* 0x38 */ s32 is_shown;
    /* 0x3C */ u8 pad_3C[0x14];
    /* 0x50 */ s32 regions[4];
} WaterSheetVars;

typedef char WaterSheetVarsSizeCheck[(sizeof(WaterSheetVars) == 0x60) ? 1 : -1];

#endif /* PVARS_WATER_SHEET_H */
