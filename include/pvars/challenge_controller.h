#ifndef PVARS_CHALLENGE_CONTROLLER_H
#define PVARS_CHALLENGE_CONTROLLER_H

#include "common.h"

/*
 * Class 2198.
 * Its update: challenge_controller_update.
 */
typedef struct ChallengeControllerVars {
    /* 0x000 */ u8 pad_000[0x4];
    /* 0x004 */ s32 cuboid_index;
    /* 0x008 */ s32 turn_speed;
    /* 0x00C */ u8 pad_00C[0xC];
    /* 0x018 */ s32 start_value;
    /* 0x01C */ u8 pad_01C[0xF4];
    /* 0x110 */ s32 turning_count;
    /* 0x114 */ s32 spinning_count;
    /* 0x118 */ s32 list_count;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 pad_120[0x4];
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 color_a;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ s32 wait_timer;
    /* 0x134 */ u8 pad_134[0x1C];
} ChallengeControllerVars;

typedef char ChallengeControllerVarsSizeCheck[(sizeof(ChallengeControllerVars) == 0x150) ? 1 : -1];

#endif /* PVARS_CHALLENGE_CONTROLLER_H */
