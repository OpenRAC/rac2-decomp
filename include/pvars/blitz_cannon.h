#ifndef PVARS_BLITZ_CANNON_H
#define PVARS_BLITZ_CANNON_H

#include "common.h"

/*
 * Class 2801 (MOBY_CLASS_BLITZ_CANNON).
 * Its update: UpdateSpreadWeapon.
 */
typedef struct BlitzCannonVars {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 ammo;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 position[4];
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 direction[4];
} BlitzCannonVars;

#endif /* PVARS_BLITZ_CANNON_H */
