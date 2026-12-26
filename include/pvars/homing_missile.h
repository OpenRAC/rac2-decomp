#ifndef PVARS_HOMING_MISSILE_H
#define PVARS_HOMING_MISSILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3070.
 * Its update: UpdateHomingMissile.
 */
typedef struct HomingMissileVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 spin_x;
    /* 0x08 */ f32 spin_y;
    /* 0x0C */ f32 spin_z;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 save_index;
    /* 0x18 */ s32 save_record;
    /* 0x1C */ struct Moby *target;
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 effect_slot;
    /* 0x38 */ s32 timer;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ f32 roll_speed;
    /* 0x48 */ f32 pitch_speed;
    /* 0x4C */ f32 yaw_speed;
} HomingMissileVars;

#endif /* PVARS_HOMING_MISSILE_H */
