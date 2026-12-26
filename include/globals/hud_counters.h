#ifndef GLOBALS_HUD_COUNTERS_H
#define GLOBALS_HUD_COUNTERS_H
#include "common.h"

/* The record of g_hud_counters: HudCounters struct. */
typedef struct HudCounters {
    /* 0x000 */ u8 pad_000[0x18];
    /* 0x018 */ s32 counter;
    /* 0x01C */ s32 icons;
} HudCounters;

#endif
