#ifndef PVARS_GOAL_CONTROLLER_H
#define PVARS_GOAL_CONTROLLER_H

#include "common.h"

/*
 * Class 4917.
 * Its update: goal_controller_update.
 */
typedef struct GoalControllerVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ u8 pad_10[0x38];
    /* 0x48 */ void *unk_48;
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ u8 pad_50[0x18];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ f32 unk_74;
} GoalControllerVars;

#endif /* PVARS_GOAL_CONTROLLER_H */
