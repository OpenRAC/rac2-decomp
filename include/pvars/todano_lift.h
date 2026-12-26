#ifndef PVARS_TODANO_LIFT_H
#define PVARS_TODANO_LIFT_H

#include "structs/moby_blocks.h"

/*
 * Class 4056 (MOBY_CLASS_ELEVATOR_DAM).
 * Its update: UpdateTodanoLift.
 */
typedef struct TodanoLiftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 direction;
    /* 0x6C */ f32 rise_velocity;
    /* 0x70 */ f32 start_position[4];
    /* 0x80 */ s32 sound;
    /* 0x84 */ u8 pad_84[0xC];
} TodanoLiftVars;

typedef char TodanoLiftVarsSizeCheck[(sizeof(TodanoLiftVars) == 0x90) ? 1 : -1];

#endif /* PVARS_TODANO_LIFT_H */
