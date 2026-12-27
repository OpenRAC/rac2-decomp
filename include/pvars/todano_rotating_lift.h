#ifndef PVARS_TODANO_ROTATING_LIFT_H
#define PVARS_TODANO_ROTATING_LIFT_H

#include "common.h"

/*
 * Class 4028.
 * Its update: UpdateTodanoRotatingLift.
 */
typedef struct TodanoRotatingLiftVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 node;
    /* 0x64 */ s32 destination;
    /* 0x68 */ f32 angular_speed;
    /* 0x6C */ f32 speed;
    /* 0x70 */ f32 origin[4];
    /* 0x80 */ s32 sound;
    /* 0x84 */ f32 target_height;
    /* 0x88 */ f32 target_angle;
    /* 0x8C */ s32 timer;
} TodanoRotatingLiftVars;

#endif /* PVARS_TODANO_ROTATING_LIFT_H */
