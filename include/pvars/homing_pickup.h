#ifndef PVARS_HOMING_PICKUP_H
#define PVARS_HOMING_PICKUP_H

#include "common.h"

/*
 * Class 4303.
 * Its update: UpdateHomingPickup.
 */
typedef struct HomingPickupVars {
    /* 0x00 */ f32 phase[4];
    /* 0x10 */ f32 rate[4];
    /* 0x20 */ s32 alpha[4];
    /* 0x30 */ f32 size[4];
    /* 0x40 */ f32 velocity[4];
} HomingPickupVars;

#endif /* PVARS_HOMING_PICKUP_H */
