#ifndef PVARS_WATER_PATCH_H
#define PVARS_WATER_PATCH_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 4685.
 * Its update: water_patch_update.
 */
typedef struct WaterPatchVars {
    /* 0x00 */ f32 high_z; /* the first part is WaterControl */
    /* 0x04 */ f32 low_z;
    /* 0x08 */ f32 wave_angle;
    /* 0x0C */ f32 wave_speed;
    /* 0x10 */ s32 first_tile;
    /* 0x14 */ u8 is_frozen;
    /* 0x15 */ u8 shots_to_freeze;
    /* 0x16 */ s16 freeze_timer;
    /* 0x18 */ s32 tile_group;
    /* 0x1C */ s32 model;
    /* 0x20 */ s32 path;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 splash_height;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ struct Moby *children[4];
} WaterPatchVars;

typedef char WaterPatchVarsSizeCheck[(sizeof(WaterPatchVars) == 0x40) ? 1 : -1];

#endif /* PVARS_WATER_PATCH_H */
