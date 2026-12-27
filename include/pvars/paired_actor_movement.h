#ifndef PVARS_PAIRED_ACTOR_MOVEMENT_H
#define PVARS_PAIRED_ACTOR_MOVEMENT_H

#include "common.h"
#include "structs/vector.h"

struct Moby;

/*
 * Its update: UpdatePairedActorMovement.
 */
typedef struct PairedActorMovementVars {
    /* 0x00 */ struct Moby *actors[2];
    /* 0x08 */ f32 steering[2];
    /* 0x10 */ Vec4 positions[2];
    /* 0x30 */ Vec4 velocities[2];
    /* 0x50 */ s32 timers[2];
    /* 0x58 */ s32 scores[2];
    /* 0x60 */ s32 phase;
} PairedActorMovementVars;

#endif /* PVARS_PAIRED_ACTOR_MOVEMENT_H */
