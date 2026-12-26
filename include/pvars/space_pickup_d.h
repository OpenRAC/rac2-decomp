#ifndef PVARS_SPACE_PICKUP_D_H
#define PVARS_SPACE_PICKUP_D_H

#include "common.h"

/*
 * Class 4479.
 * Its update: space_pickup_home_and_reward_d.
 */
typedef struct SpacePickupDVars {
    /* 0x00 */ f32 phase[4];
    /* 0x10 */ f32 rate[4];
    /* 0x20 */ s32 alpha[4];
    /* 0x30 */ f32 size[4];
    /* 0x40 */ f32 velocity[4];
} SpacePickupDVars;

#endif /* PVARS_SPACE_PICKUP_D_H */
