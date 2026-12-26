#ifndef PVARS_BOLT_CRANK_H
#define PVARS_BOLT_CRANK_H

#include "common.h"

/*
 * Class 2903.
 * Its update: UpdateBoltCrank.
 */
typedef struct BoltCrankVars {
    /* 0x00 */ f32 progress;
    /* 0x04 */ u8 pad_04[0x10];
    /* 0x14 */ s32 frames;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 push;
    /* 0x20 */ s32 cuboid;
    /* 0x24 */ s32 fall_speed;
    /* 0x28 */ f32 camera_distance;
    /* 0x2C */ f32 camera_height;
    /* 0x30 */ f32 turns;
    /* 0x34 */ s32 checkpoint_cuboid;
    /* 0x38 */ s32 is_done;
    /* 0x3C */ f32 start_z;
} BoltCrankVars;

typedef char BoltCrankVarsSizeCheck[(sizeof(BoltCrankVars) == 0x40) ? 1 : -1];

#endif /* PVARS_BOLT_CRANK_H */
