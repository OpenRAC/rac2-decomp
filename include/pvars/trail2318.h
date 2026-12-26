#ifndef PVARS_TRAIL2318_H
#define PVARS_TRAIL2318_H

#include "structs/moby_blocks.h"

/*
 * Class 2318.
 * Its update: trail_follow_update.
 */
typedef struct Trail2318Vars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ MobyRide ride;
    /* 0x90 */ f32 last_position[4];
} Trail2318Vars;

typedef char Trail2318VarsSizeCheck[(sizeof(Trail2318Vars) == 0xA0) ? 1 : -1];

#endif /* PVARS_TRAIL2318_H */
