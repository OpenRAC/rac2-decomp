#ifndef PVARS_PICKUP_FLIGHT_H
#define PVARS_PICKUP_FLIGHT_H

#include "common.h"

struct Moby;

/*
 * Something that flies to the one who gets it.
 * Its function: pickup_start_fly_to_target.
 */
typedef struct PickupFlightVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 axis[4];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ f32 spin[4];
    /* 0x40 */ u8 pad_40[0x4];
    /* 0x44 */ s32 delay;
    /* 0x48 */ f32 lift_angle;
    /* 0x4C */ f32 side_angle;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ u8 *target;
    /* 0x64 */ f32 progress;
} PickupFlightVars;

#endif /* PVARS_PICKUP_FLIGHT_H */
