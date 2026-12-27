#ifndef PVARS_FALLING_RIDE_H
#define PVARS_FALLING_RIDE_H

#include "common.h"

struct Moby;

/*
 * A falling platform the hero can ride.
 * Its function: ride_platform_can_start.
 */
typedef struct FallingRideVars {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ f32 fall_speed;
    /* 0x9C */ struct Moby *carried;
    /* 0xA0 */ s32 trigger_moby;
} FallingRideVars;

#endif /* PVARS_FALLING_RIDE_H */
