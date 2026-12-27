#ifndef PVARS_MAKTAR_PATH_FOLLOWER_H
#define PVARS_MAKTAR_PATH_FOLLOWER_H

#include "common.h"

/*
 * Class 2803.
 * Its update: path_follower_update_l02.
 */
typedef struct MaktarPathFollowerVars {
    /* 0x000 */ s32 path;
    /* 0x004 */ f32 near_distance;
    /* 0x008 */ f32 look_ahead_distance;
    /* 0x00C */ u8 pad_00C[0x14];
    /* 0x020 */ f32 path_bounds[4];
    /* 0x030 */ s32 from_index;
    /* 0x034 */ s32 unk_034;
    /* 0x038 */ f32 heading;
    /* 0x03C */ s32 look_ahead_points;
    /* 0x040 */ s32 point_step;
    /* 0x044 */ f32 progress;
    /* 0x048 */ u8 pad_048[0x1C8];
} MaktarPathFollowerVars;

typedef char MaktarPathFollowerVarsSizeCheck[(sizeof(MaktarPathFollowerVars) == 0x210) ? 1 : -1];

#endif /* PVARS_MAKTAR_PATH_FOLLOWER_H */
