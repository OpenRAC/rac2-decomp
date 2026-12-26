#ifndef PVARS_BLITZ_CANNON_H
#define PVARS_BLITZ_CANNON_H

#include "common.h"

/*
 * Class 2801 (MOBY_CLASS_BLITZ_CANNON).
 * Its update: UpdateSpreadWeapon.
 */
typedef struct BlitzCannonVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 cooldown_frames;
    /* 0x06 */ s16 fire_delay;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 ammo;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 position[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 direction[4];
} BlitzCannonVars;

#endif /* PVARS_BLITZ_CANNON_H */
