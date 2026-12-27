#ifndef PVARS_HOMING_SHOT2_H
#define PVARS_HOMING_SHOT2_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 1498.
 * Its update: homing_shot_update_l00.
 */
typedef struct HomingShot2Vars {
    /* 0x00 */ f32 direction_x;
    /* 0x04 */ f32 direction_y;
    /* 0x08 */ f32 direction_z;
    /* 0x0C */ void *owner;
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 trail_length;
    /* 0x1C */ u8 pad_1C[0x8];
    /* 0x24 */ s16 timer;
    /* 0x26 */ u8 has_split;
    /* 0x27 */ u8 bounces;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 trail_point;
    /* 0x30 */ f32 side[4];
    /* 0x40 */ f32 lead[4];
    /* 0x50 */ s32 effect_slot;
} HomingShot2Vars;

#endif /* PVARS_HOMING_SHOT2_H */
