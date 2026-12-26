#ifndef PVARS_DAMOSEL_LAVA_GUN_H
#define PVARS_DAMOSEL_LAVA_GUN_H

#include "common.h"

/*
 * Class 1481 (MOBY_CLASS_LAVA_GUN).
 * Its update: UpdateHeldBeamWeapon, lava_l00_gun_update, lava_l18_gun_update.
 */
typedef struct DamoselLavaGunVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 ring_count;
    /* 0x48 */ s32 ring_head;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
} DamoselLavaGunVars;

#endif /* PVARS_DAMOSEL_LAVA_GUN_H */
