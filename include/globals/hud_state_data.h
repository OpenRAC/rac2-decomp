#ifndef GLOBALS_HUD_STATE_DATA_H
#define GLOBALS_HUD_STATE_DATA_H
#include "common.h"

struct Moby;

/* The record of g_level_challenge_state_l25: HudState cast and mission ctx. */
typedef struct HudStateData {
    /* 0x000 */ f32 *health;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ s32 paused;
    /* 0x014 */ s32 completed;
    /* 0x018 */ u8 pad_018[0xC];
    /* 0x024 */ s32 enabled;
    /* 0x028 */ u8 pad_028[0x4];
    /* 0x02C */ s32 timer_visible;
    /* 0x030 */ f32 scale;
    /* 0x034 */ u8 pad_034[0x20];
    /* 0x054 */ void *death_callback;
    /* 0x058 */ u8 pad_058[0x20];
    /* 0x078 */ struct Moby *owner;
} HudStateData;

#endif
