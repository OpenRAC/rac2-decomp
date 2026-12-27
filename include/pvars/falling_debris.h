#ifndef PVARS_FALLING_DEBRIS_H
#define PVARS_FALLING_DEBRIS_H

#include "common.h"

/*
 * Class 1086.
 * Its update: falling_debris_update_l03, falling_debris_update_l00, falling_debris_update_l01.
 */
typedef struct FallingDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 spin[4];
} FallingDebrisVars;

#endif /* PVARS_FALLING_DEBRIS_H */
