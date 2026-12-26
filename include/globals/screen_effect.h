#ifndef GLOBALS_SCREEN_EFFECT_H
#define GLOBALS_SCREEN_EFFECT_H
#include "common.h"

/* One entry of g_screen_effect: ScreenEffect struct. */
typedef struct ScreenEffect {
    /* 0x000 */ s32 enabled;
    /* 0x004 */ u32 color;
    /* 0x008 */ u64 command;
} ScreenEffect;

#endif
