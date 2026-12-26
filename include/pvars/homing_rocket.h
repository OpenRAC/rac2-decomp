#ifndef PVARS_HOMING_ROCKET_H
#define PVARS_HOMING_ROCKET_H

#include "common.h"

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
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 radius;
    /* 0x34 */ u8 pad_34[0x8];
    /* 0x3C */ f32 yaw;
    /* 0x40 */ f32 pitch;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ s16 timer_4C;
    /* 0x4E */ s16 unk_4E;
} HomingRocketVars;

#endif /* PVARS_HOMING_ROCKET_H */
