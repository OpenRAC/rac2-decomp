#ifndef PVARS_FALLING_DEBRIS_H
#define PVARS_FALLING_DEBRIS_H

#include "common.h"

/*
 * Class 1086.
 * Its update: entity_age_and_blend, falling_l00_debris_update, falling_l01_debris_update.
 */
typedef struct FallingDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 spin[4];
} FallingDebrisVars;

#endif /* PVARS_FALLING_DEBRIS_H */
