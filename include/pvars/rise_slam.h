#ifndef PVARS_RISE_SLAM_H
#define PVARS_RISE_SLAM_H

#include "common.h"

/*
 * Class 4607.
 * Its update: rise_slam_object_update.
 */
typedef struct RiseSlamVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 effect_z;
    /* 0x08 */ f32 base_z;
    /* 0x0C */ s32 velocity;
    /* 0x10 */ f32 fall_acceleration;
    /* 0x14 */ f32 rise_speed;
    /* 0x18 */ f32 acceleration;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 burst_amount;
    /* 0x28 */ f32 rise_height;
    /* 0x2C */ s32 burst_kinds;
    /* 0x30 */ f32 spread;
    /* 0x34 */ u32 color_end;
    /* 0x38 */ u32 color_start;
    /* 0x3C */ s32 last_kind;
    /* 0x40 */ s32 burst_life;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u32 unk_4C;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 start_delay;
} RiseSlamVars;

typedef char RiseSlamVarsSizeCheck[(sizeof(RiseSlamVars) == 0x60) ? 1 : -1];

#endif /* PVARS_RISE_SLAM_H */
