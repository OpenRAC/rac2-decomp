#ifndef PVARS_ELEVATOR_PLATFORM_H
#define PVARS_ELEVATOR_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Classes 2792, 2793.
 * Its update: elevator_platform_update.
 */
typedef struct ElevatorPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ s32 link;
    /* 0x68 */ s32 group_list;
    /* 0x6C */ s32 is_powered;
    /* 0x70 */ f32 original_height;
    /* 0x74 */ f32 speed;
    /* 0x78 */ s32 sound;
    /* 0x7C */ s32 goes_up;
} ElevatorPlatformVars;

typedef char ElevatorPlatformVarsSizeCheck[(sizeof(ElevatorPlatformVars) == 0x80) ? 1 : -1];

#endif /* PVARS_ELEVATOR_PLATFORM_H */
