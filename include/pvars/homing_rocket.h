#ifndef PVARS_HOMING_ROCKET_H
#define PVARS_HOMING_ROCKET_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2749.
 * Its update: homing_rocket_update.
 */
typedef struct HomingRocketVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ struct Moby *owner;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ struct Moby *target;
    /* 0x2C */ f32 target_height;
    /* 0x30 */ f32 radius;
    /* 0x34 */ f32 yaw_velocity;
    /* 0x38 */ f32 pitch_velocity;
    /* 0x3C */ f32 yaw;
    /* 0x40 */ f32 pitch;
    /* 0x44 */ f32 target_radius;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ s16 timer_4C;
    /* 0x4E */ s16 jitter_divider;
} HomingRocketVars;

#endif /* PVARS_HOMING_ROCKET_H */
