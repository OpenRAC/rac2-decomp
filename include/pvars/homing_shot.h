#ifndef PVARS_HOMING_SHOT_H
#define PVARS_HOMING_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3259.
 * Its update: homing_shot_update_2_l00.
 */
typedef struct HomingShotVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 angle_2;
    /* 0x0C */ f32 angle_3;
    /* 0x10 */ u8 pad_10[0xC];
    /* 0x1C */ struct Moby *target;
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ f32 speed;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 timer;
    /* 0x3C */ f32 life_step;
    /* 0x40 */ f32 alpha;
    /* 0x44 */ f32 roll_speed;
    /* 0x48 */ f32 pitch_speed;
    /* 0x4C */ f32 yaw_speed;
} HomingShotVars;

#endif /* PVARS_HOMING_SHOT_H */
