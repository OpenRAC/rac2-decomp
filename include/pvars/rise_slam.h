#ifndef PVARS_RISE_SLAM_H
#define PVARS_RISE_SLAM_H

#include "common.h"

/*
 * Class 4607.
 * Its update: rise_slam_object_update.
 */
typedef struct RiseSlamVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 acceleration;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u32 unk_34;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u32 unk_4C;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} RiseSlamVars;

typedef char RiseSlamVarsSizeCheck[(sizeof(RiseSlamVars) == 0x60) ? 1 : -1];

#endif /* PVARS_RISE_SLAM_H */
