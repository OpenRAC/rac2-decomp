#ifndef PVARS_SPACE_PICKUP_D_H
#define PVARS_SPACE_PICKUP_D_H

#include "common.h"

/*
 * Class 4479.
 * Its update: space_pickup_home_and_reward_d.
 */
typedef struct SpacePickupDVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 velocity[4];
} SpacePickupDVars;

#endif /* PVARS_SPACE_PICKUP_D_H */
