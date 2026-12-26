#ifndef PVARS_ELEVATOR_H
#define PVARS_ELEVATOR_H

#include "structs/moby_blocks.h"

/*
 * Class 4675.
 * Its update: elevator_l20_update.
 */
typedef struct ElevatorVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 upper_y;
    /* 0x64 */ f32 lower_y;
    /* 0x68 */ s32 speed;
    /* 0x6C */ f32 acceleration;
    /* 0x70 */ f32 middle_y;
    /* 0x74 */ s32 is_moving;
    /* 0x78 */ s32 is_allowed;
    /* 0x7C */ s32 slot_index;
} ElevatorVars;

typedef char ElevatorVarsSizeCheck[(sizeof(ElevatorVars) == 0x80) ? 1 : -1];

#endif /* PVARS_ELEVATOR_H */
