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
    /* 0x018 */ s32 disabled;
    /* 0x01C */ s32 restore_mode;
    /* 0x020 */ struct Moby *gates[20];
    /* 0x070 */ struct Moby *platforms[20];
    /* 0x0C0 */ struct Moby *rotators[20];
    /* 0x110 */ s32 gate_count;
    /* 0x114 */ s32 platform_count;
    /* 0x118 */ s32 rotator_count;
    /* 0x11C */ s32 completed;
    /* 0x120 */ struct Moby *decoration;
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 angles[2];
    /* 0x130 */ s32 wait_timer;
    /* 0x134 */ f32 saved_brightness;
    /* 0x138 */ f32 saved_alpha;
    /* 0x13C */ s32 saved_item;
    /* 0x140 */ s32 selector;
    /* 0x144 */ s32 selector_mode;
    /* 0x148 */ s32 previous_selector;
    /* 0x14C */ u8 pad_14C[0x4];
} ChallengeControllerVars;

typedef char ChallengeControllerVarsSizeCheck[(sizeof(ChallengeControllerVars) == 0x150) ? 1 : -1];

#endif /* PVARS_CHALLENGE_CONTROLLER_H */
