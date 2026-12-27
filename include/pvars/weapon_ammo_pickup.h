#ifndef PVARS_WEAPON_AMMO_PICKUP_H
#define PVARS_WEAPON_AMMO_PICKUP_H

#include "common.h"

/*
 * Its update: UpdateWeaponAmmoPickup.
 */
typedef struct WeaponAmmoPickupVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 unk_10[0x38];
    /* 0x48 */ f32 speed_limit;
    /* 0x4C */ u8 pad_4C[0x10];
    /* 0x5C */ u8 f5_c;
    /* 0x5D */ u8 pad_5D[0x3];
    /* 0x60 */ s32 amount;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 weapon;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ f32 pull;
    /* 0x78 */ f32 ground_z;
    /* 0x7C */ s32 f7_c;
} WeaponAmmoPickupVars;

#endif /* PVARS_WEAPON_AMMO_PICKUP_H */
