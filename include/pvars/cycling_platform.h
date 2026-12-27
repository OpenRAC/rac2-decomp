#ifndef PVARS_CYCLING_PLATFORM_H
#define PVARS_CYCLING_PLATFORM_H

#include "structs/moby_blocks.h"

enum CyclingPlatformState {
    CYCLING_PLATFORM_RISES = 1,
    CYCLING_PLATFORM_WAITS_ABOVE = 2,
    CYCLING_PLATFORM_SINKS = 3,
    CYCLING_PLATFORM_WAITS_BELOW = 4
};

/*
 * Class 4678.
 * Its update: cycling_platform_update.
 */
typedef struct CyclingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 speed;
    /* 0x74 */ s32 duration;
    /* 0x78 */ s32 start_delay;
    /* 0x7C */ s32 lower_delay;
    /* 0x80 */ s32 upper_delay;
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 velocity;
    /* 0x8C */ f32 target_z;
} CyclingPlatformVars;

typedef char CyclingPlatformVarsSizeCheck[(sizeof(CyclingPlatformVars) == 0x90) ? 1 : -1];

#endif /* PVARS_CYCLING_PLATFORM_H */
