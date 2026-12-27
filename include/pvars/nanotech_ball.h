#ifndef PVARS_NANOTECH_BALL_H
#define PVARS_NANOTECH_BALL_H

#include "common.h"
#include "structs/moby.h"

struct Moby;
struct Particle;

/* Moby.state */
enum NanotechBallState {
    NANOTECH_BALL_ON_CRATE = 1,
    NANOTECH_BALL_FLOATS = 2,
    NANOTECH_BALL_FLIES_TO_HERO = 3,
    NANOTECH_BALL_KEEPS_SLOTS = 4 /* the ball that turns the slots of all */
};

/*
 * Class 806.
 * Its update: nanotech_ball_update.
 */
typedef struct NanotechBallVars {
    /* 0x00 */ f32 bob_offset; /* how far it is above its place */
    /* 0x04 */ f32 bob_phase;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 pending_heals;
    /* 0x0C */ struct Moby *target; /* what it rides on */
    /* 0x10 */ f32 gravity_offset[4];
    /* 0x20 */ f32 spin_axis[3];
    /* 0x2C */ f32 spin;
    /* 0x30 */ struct Particle *slots[8]; /* the lights that fly around it */
    /* 0x50 */ f32 gravity;
    /* 0x54 */ s16 flight_timer;
    /* 0x56 */ u8 collected;
    /* 0x57 */ u8 is_purple;
    /* 0x58 */ s16 timers[4];
    /* 0x60 */ f32 angles[4];
    /* 0x70 */ f32 push_position[4];
} NanotechBallVars;

#endif /* PVARS_NANOTECH_BALL_H */
