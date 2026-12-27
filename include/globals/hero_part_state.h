#ifndef GLOBALS_HERO_PART_STATE_H
#define GLOBALS_HERO_PART_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l26: Hero with count mode parts. */
typedef struct HeroPartState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0xA];
    /* 0x050 */ char *output;
    /* 0x054 */ u8 pad_054[0x138];
    /* 0x18C */ char *parts[4];
} HeroPartState;

#endif
