#ifndef PVARS_AMMO_PICKUP_H
#define PVARS_AMMO_PICKUP_H

#include "common.h"

/*
 * Class 204.
 * Its update: ammo_pickup_update.
 */
typedef struct AmmoPickupVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x2];
    /* 0x06 */ s16 delay;
    /* 0x08 */ s32 sound_item;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ f32 fall_speed;
    /* 0x28 */ f32 ground_z;
} AmmoPickupVars;

#endif /* PVARS_AMMO_PICKUP_H */
