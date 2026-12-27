#ifndef PVARS_CHALLENGE_CONTROLLER_H
#define PVARS_CHALLENGE_CONTROLLER_H

#include "common.h"

struct Moby;

/*
 * Class 2198.
 * Its update: challenge_controller_update.
 */
typedef struct ChallengeControllerVars {
    /* 0x000 */ s32 record;
    /* 0x004 */ s32 cuboid_index;
    /* 0x008 */ s32 turn_speed;
    /* 0x00C */ s32 unk_00C;
    /* 0x010 */ s32 linked[2];
    /* 0x018 */ struct Moby *start_value;
    /* 0x01C */ s32 restore_mode;
    /* 0x020 */ void *gates[20];
    /* 0x070 */ void *platforms[20];
    /* 0x0C0 */ void *rotators[20];
    /* 0x110 */ s32 turning_count;
    /* 0x114 */ s32 spinning_count;
    /* 0x118 */ s32 list_count;
    /* 0x11C */ s32 completed;
    /* 0x120 */ void *decoration;
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 color_a;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ s32 wait_timer;
    /* 0x134 */ f32 saved_brightness;
    /* 0x138 */ f32 saved_alpha;
    /* 0x13C */ s32 saved_camera;
    /* 0x140 */ s32 selector;
    /* 0x144 */ s32 selector_mode;
    /* 0x148 */ s32 previous_selector;
    /* 0x14C */ u8 pad_14C[0x4];
} ChallengeControllerVars;

typedef char ChallengeControllerVarsSizeCheck[(sizeof(ChallengeControllerVars) == 0x150) ? 1 : -1];

#endif /* PVARS_CHALLENGE_CONTROLLER_H */
