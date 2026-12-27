#ifndef PVARS_THERM_WATER_H
#define PVARS_THERM_WATER_H

#include "common.h"

/*
 * Classes 4018 (MOBY_CLASS_THERM_WATER), 4046, 4047, 4054, 4068.
 * Its update: effect_group_update.
 */
typedef struct ThermWaterVars {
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
    /* 0x28 */ s32 cuboid_index;
    /* 0x2C */ f32 thawed_z;
    /* 0x30 */ f32 rise_velocity;
    /* 0x34 */ f32 splash_height;
    /* 0x38 */ s32 sound;
    /* 0x3C */ u8 pad_3C[0x4];
} ThermWaterVars;

typedef char ThermWaterVarsSizeCheck[(sizeof(ThermWaterVars) == 0x40) ? 1 : -1];

#endif /* PVARS_THERM_WATER_H */
