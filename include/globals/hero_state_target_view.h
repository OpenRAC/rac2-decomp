#ifndef GLOBALS_HERO_STATE_TARGET_VIEW_H
#define GLOBALS_HERO_STATE_TARGET_VIEW_H
#include "common.h"

/* The record of g_hero_state_target_view. */
typedef struct HeroStateTargetView {
    /* 0x000 */ u8 pad_000[0xE98];
    /* 0xE98 */ char *objects[2];
    /* 0xEA0 */ s32 unk_EA0;
    /* 0xEA4 */ s32 pending;
    /* 0xEA8 */ u8 pad_EA8[0x13E8];
    /* 0x2290 */ s32 resource;
    /* 0x2294 */ u8 pad_2294[0x20];
    /* 0x22B4 */ u8 disabled;
    /* 0x22B5 */ u8 pad_22B5[0x3];
    /* 0x22B8 */ u8 enabled;
    /* 0x22B9 */ u8 pad_22B9[0x1];
    /* 0x22BA */ u8 active;
    /* 0x22BB */ u8 mode;
} HeroStateTargetView;

#endif
