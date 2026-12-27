#ifndef PVARS_OCEAN_WATER_SHEET_H
#define PVARS_OCEAN_WATER_SHEET_H

#include "common.h"

/*
 * Class 2366.
 * Its update: UpdateOceanWaterSheet.
 */
typedef struct OceanWaterSheetVars {
    /* 0x00 */ s32 draw_mode; /* 0x00: its sign selects the draw list */
    /* 0x04 */ u8 pad_04[0x10];
    /* 0x14 */ f32 level; /* 0x14 */
    /* 0x18 */ f32 scale; /* 0x18 */
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 limit; /* 0x20 */
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ s32 outer_area; /* 0x30 */
    /* 0x34 */ s32 inner_area; /* 0x34 */
    /* 0x38 */ s32 water_id; /* 0x38 */
    /* 0x3C */ f32 amplitude; /* 0x3C */
} OceanWaterSheetVars;

#endif /* PVARS_OCEAN_WATER_SHEET_H */
