#ifndef PVARS_TARGET_SEEKING_CREATURE_H
#define PVARS_TARGET_SEEKING_CREATURE_H

#include "common.h"

struct Moby;

/* Moby.state */
enum TargetSeekingCreatureState {
    SEEKER_STANDS = 1,
    SEEKER_CHASES = 2,
    SEEKER_IS_THROWN = 4,
    SEEKER_WALKS = 5,
    SEEKER_RESTS = 6,
    SEEKER_JUMPS = 8
};

/*
 * A creature that picks the nearest target and turns to it.
 * Its function: creature_update_target_seeking.
 */
typedef struct TargetSeekingCreatureVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 turn_speed;
    /* 0x5C */ u8 pad_5C[0x14];
    /* 0x70 */ s32 pick_timer;
    /* 0x74 */ u8 pad_74[0x4];
    /* 0x78 */ s32 frames;
    /* 0x7C */ u8 *target;
} TargetSeekingCreatureVars;

#endif /* PVARS_TARGET_SEEKING_CREATURE_H */
