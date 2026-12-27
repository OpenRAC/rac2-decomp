#ifndef GLOBALS_GORN_CHALLENGE_VARS_H
#define GLOBALS_GORN_CHALLENGE_VARS_H
#include "common.h"

/* The record of g_level_challenge_state_l15: struct of fields. */
typedef struct GornChallengeVars {
    /* 0x000 */ s32 initial;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ s32 active;
    /* 0x014 */ s32 rounds;
    /* 0x018 */ u8 pad_018[0xC];
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ s32 health;
    /* 0x02C */ s32 timer;
    /* 0x030 */ f32 scale;
    /* 0x034 */ u8 pad_034[0x18];
    /* 0x04C */ void *reset;
    /* 0x050 */ void *reset_all;
    /* 0x054 */ void *on_hit;
    /* 0x058 */ u8 pad_058[0x20];
    /* 0x078 */ struct Moby *controller;
} GornChallengeVars;

#endif
