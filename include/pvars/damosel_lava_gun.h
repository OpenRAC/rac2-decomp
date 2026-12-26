#ifndef PVARS_DAMOSEL_LAVA_GUN_H
#define PVARS_DAMOSEL_LAVA_GUN_H

#include "common.h"

/*
 * Class 1481 (MOBY_CLASS_LAVA_GUN).
 * Its update: UpdateHeldBeamWeapon, lava_l00_gun_update, lava_l18_gun_update.
 */
typedef struct DamoselLavaGunVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 nozzle[4];
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ s32 handle_2;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 ring_tail;
    /* 0x40 */ s32 ring_frames;
    /* 0x44 */ s32 ring_count;
    /* 0x48 */ s32 ring_head;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 stream_speed;
    /* 0x54 */ s32 stream_accel;
    /* 0x58 */ f32 scroll;
    /* 0x5C */ f32 scroll_2;
    /* 0x60 */ s32 fire_frames;
    /* 0x64 */ s32 is_firing;
} DamoselLavaGunVars;

#endif /* PVARS_DAMOSEL_LAVA_GUN_H */
