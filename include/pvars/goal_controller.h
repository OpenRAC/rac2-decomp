#ifndef PVARS_GOAL_CONTROLLER_H
#define PVARS_GOAL_CONTROLLER_H

#include "common.h"

/*
 * Class 4917.
 * Its update: goal_controller_update.
 */
typedef struct GoalControllerVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 goals[2][4];
    /* 0x40 */ u8 pad_40[0x8];
    /* 0x48 */ void *first_part;
    /* 0x4C */ void *second_part;
    /* 0x50 */ u8 pad_50[0x18];
    /* 0x68 */ s32 random_seed;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ f32 unk_74;
} GoalControllerVars;

#endif /* PVARS_GOAL_CONTROLLER_H */
