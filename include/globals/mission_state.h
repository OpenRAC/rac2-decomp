#ifndef GLOBALS_MISSION_STATE_H
#define GLOBALS_MISSION_STATE_H
#include "common.h"

/* The record of g_level_challenge_state_l10: MissionState fields. */
typedef struct MissionState {
    /* 0x000 */ s32 idx;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ s32 unk_010;
    /* 0x014 */ s32 rounds;
    /* 0x018 */ u8 pad_018[0xC];
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ s32 health;
    /* 0x02C */ s32 waiting;
    /* 0x030 */ f32 unk_030;
    /* 0x034 */ u8 pad_034[0x4];
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ u8 pad_03C[0x10];
    /* 0x04C */ void *reset;
    /* 0x050 */ void *reset_all;
    /* 0x054 */ void *on_hit;
    /* 0x058 */ u8 pad_058[0x20];
    /* 0x078 */ struct Moby *controller;
    /* 0x07C */ u8 pad_07C[0xC];
    /* 0x088 */ s32 unk_088;
    /* 0x08C */ s32 selection;
} MissionState;

#endif
