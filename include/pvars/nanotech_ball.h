#ifndef PVARS_NANOTECH_BALL_H
#define PVARS_NANOTECH_BALL_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 806.
 * Its update: nanotech_ball_update.
 */
typedef struct NanotechBallVars {
    /* 0x00 */ f32 rise_speed;
    /* 0x04 */ f32 bob_phase;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 pending_heals;
    /* 0x0C */ struct Moby *target;
    /* 0x10 */ f32 gravity_offset[4];
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ f32 spin;
    /* 0x30 */ void *slots[8];
    /* 0x50 */ f32 gravity;
    /* 0x54 */ s16 flight_timer;
    /* 0x56 */ u8 collected;
    /* 0x57 */ u8 uses_second_colors;
    /* 0x58 */ s16 timers[4];
    /* 0x60 */ f32 angles[4];
    /* 0x70 */ f32 push_position[4];
} NanotechBallVars;

#endif /* PVARS_NANOTECH_BALL_H */
