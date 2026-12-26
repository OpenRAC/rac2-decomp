#ifndef PVARS_THERM_WATER_H
#define PVARS_THERM_WATER_H

#include "common.h"

/*
 * Classes 4018 (MOBY_CLASS_THERM_WATER), 4046, 4047, 4054, 4068.
 * Its update: effect_group_update.
 */
typedef struct ThermWaterVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 pad_15[0x3];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ s32 cuboid_index;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 rise_velocity;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 sound;
    /* 0x3C */ u8 pad_3C[0x4];
} ThermWaterVars;

typedef char ThermWaterVarsSizeCheck[(sizeof(ThermWaterVars) == 0x40) ? 1 : -1];

#endif /* PVARS_THERM_WATER_H */
