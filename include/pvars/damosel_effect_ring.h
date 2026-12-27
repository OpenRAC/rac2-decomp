#ifndef PVARS_DAMOSEL_EFFECT_RING_H
#define PVARS_DAMOSEL_EFFECT_RING_H

#include "common.h"

/*
 * Class 3929.
 * Its update: effect_ring_update.
 */
typedef struct DamoselEffectRingVars {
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
    /* 0x28 */ s32 region;
    /* 0x2C */ f32 splash_height;
} DamoselEffectRingVars;

typedef char DamoselEffectRingVarsSizeCheck[(sizeof(DamoselEffectRingVars) == 0x30) ? 1 : -1];

#endif /* PVARS_DAMOSEL_EFFECT_RING_H */
