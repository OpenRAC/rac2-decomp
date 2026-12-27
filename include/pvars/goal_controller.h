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
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 sway;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 random_seed;
    /* 0x6C */ s32 lift_timer;
    /* 0x70 */ s32 rounds;
    /* 0x74 */ f32 drop;
} GoalControllerVars;

#endif /* PVARS_GOAL_CONTROLLER_H */
