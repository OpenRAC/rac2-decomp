#ifndef PVARS_TARGET_FOLLOWER_H
#define PVARS_TARGET_FOLLOWER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2456.
 * Its update: target_follower_update_l08.
 */
typedef struct TargetFollowerVars {
    /* 0x00 */ f32 goal_x;
    /* 0x04 */ f32 goal_y;
    /* 0x08 */ f32 goal_z;
    /* 0x0C */ f32 follower_initial;
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 grow;
} TargetFollowerVars;

#endif /* PVARS_TARGET_FOLLOWER_H */
