#ifndef PVARS_TRIGGERED2759_H
#define PVARS_TRIGGERED2759_H

#include "common.h"

/*
 * Class 2759.
 * Its update: triggered_turn_update.
 */
typedef struct Triggered2759Vars {
    /* 0x00 */ s32 watched_group;
    /* 0x04 */ f32 turn;
    /* 0x08 */ s32 is_done;
    /* 0x0C */ s32 camera_cuboid;
    /* 0x10 */ s32 camera;
    /* 0x14 */ s32 has_goal;
    /* 0x18 */ f32 goal_angle;
    /* 0x1C */ u8 pad_1C[0x4];
} Triggered2759Vars;

typedef char Triggered2759VarsSizeCheck[(sizeof(Triggered2759Vars) == 0x20) ? 1 : -1];

#endif /* PVARS_TRIGGERED2759_H */
