#ifndef PVARS_PATH_FOLLOWER_H
#define PVARS_PATH_FOLLOWER_H

#include "common.h"

/*
 * Class 2591.
 * Its update: path_follower_update_l11.
 */
typedef struct PathFollowerVars {
    /* 0x00 */ s32 path;
    /* 0x04 */ f32 speed_scale;
    /* 0x08 */ f32 wait_time;
    /* 0x0C */ f32 velocity;
    /* 0x10 */ f32 acceleration;
    /* 0x14 */ s32 goal_end;
    /* 0x18 */ f32 amount;
    /* 0x1C */ s32 wait_frames;
} PathFollowerVars;

typedef char PathFollowerVarsSizeCheck[(sizeof(PathFollowerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_PATH_FOLLOWER_H */
