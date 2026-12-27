#ifndef PVARS_MOVING_TARGET_H
#define PVARS_MOVING_TARGET_H

#include "common.h"

struct Moby;

/*
 * A practice target that hangs, turns and bobs.
 * Its function: target_update_moving_on_path.
 */
typedef struct MovingTargetVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 height;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x48];
    /* 0x60 */ void *unk_60;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ f32 swing_angle;
    /* 0x6C */ f32 swing_speed;
    /* 0x70 */ s16 seg;
    /* 0x72 */ s16 is_hit;
    /* 0x74 */ u8 pad_74[0x8];
    /* 0x7C */ f32 bob_height;
    /* 0x80 */ f32 bob_angle;
    /* 0x84 */ f32 bob_speed;
} MovingTargetVars;

#endif /* PVARS_MOVING_TARGET_H */
