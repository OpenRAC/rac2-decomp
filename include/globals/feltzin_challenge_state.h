#ifndef GLOBALS_FELTZIN_CHALLENGE_STATE_H
#define GLOBALS_FELTZIN_CHALLENGE_STATE_H
#include "common.h"

struct Moby;

/* The record of g_level_challenge_state_l05: used in resets. */
typedef struct FeltzinChallengeState {
    /* 0x000 */ s32 count;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ s32 objectives;
    /* 0x014 */ s32 wave;
    /* 0x018 */ u8 pad_018[0xC];
    /* 0x024 */ s32 enabled;
    /* 0x028 */ s32 health;
    /* 0x02C */ s32 pending;
    /* 0x030 */ f32 radius;
    /* 0x034 */ u8 pad_034[0x4];
    /* 0x038 */ s32 path;
    /* 0x03C */ u8 pad_03C[0x10];
    /* 0x04C */ void *callbacks[3];
    /* 0x058 */ u8 pad_058[0x20];
    /* 0x078 */ struct Moby *object;
    /* 0x07C */ s32 timer;
    /* 0x080 */ s32 flag;
    /* 0x084 */ u8 pad_084[0xC];
    /* 0x090 */ s32 mode;
    /* 0x094 */ u8 pad_094[0x8];
    /* 0x09C */ s32 settings[4];
} FeltzinChallengeState;

#endif
