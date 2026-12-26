#ifndef PVARS_DAMOSEL_EFFECT_RING_H
#define PVARS_DAMOSEL_EFFECT_RING_H

#include "common.h"

/*
 * Class 3929.
 * Its update: effect_ring_update.
 */
typedef struct DamoselEffectRingVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 count;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 count_table_row;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ s32 region;
    /* 0x2C */ f32 splash_height;
} DamoselEffectRingVars;

typedef char DamoselEffectRingVarsSizeCheck[(sizeof(DamoselEffectRingVars) == 0x30) ? 1 : -1];

#endif /* PVARS_DAMOSEL_EFFECT_RING_H */
