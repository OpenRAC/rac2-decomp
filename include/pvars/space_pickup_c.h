#ifndef PVARS_SPACE_PICKUP_C_H
#define PVARS_SPACE_PICKUP_C_H

#include "common.h"

/*
 * Class 4477.
 * Its update: space_pickup_home_and_reward_c.
 */
typedef struct SpacePickupCVars {
    /* 0x00 */ f32 spin[4];
    /* 0x10 */ f32 spin_speed[4];
    /* 0x20 */ s32 unk_20[4];
    /* 0x30 */ f32 size[4];
    /* 0x40 */ f32 velocity[4];
} SpacePickupCVars;

#endif /* PVARS_SPACE_PICKUP_C_H */
