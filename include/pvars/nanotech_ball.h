#ifndef PVARS_NANOTECH_BALL_H
#define PVARS_NANOTECH_BALL_H

#include "common.h"

struct Moby;

/*
 * Class 806.
 * Its update: nanotech_ball_update.
 */
typedef struct NanotechBallVars {
    /* 0x00 */ f32 rise_speed;
    /* 0x04 */ u8 pad_04[0x8];
    /* 0x0C */ struct Moby *target;
    /* 0x10 */ f32 gravity_offset[4];
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ f32 spin;
    /* 0x30 */ u8 pad_30[0x20];
    /* 0x50 */ f32 gravity;
    /* 0x54 */ u8 pad_54[0x3];
    /* 0x57 */ u8 uses_second_colors;
    /* 0x58 */ s16 timers[4];
    /* 0x60 */ f32 angles[4];
    /* 0x70 */ f32 push_position[4];
} NanotechBallVars;

#endif /* PVARS_NANOTECH_BALL_H */
