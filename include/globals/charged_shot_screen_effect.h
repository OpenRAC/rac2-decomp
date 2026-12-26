#ifndef GLOBALS_CHARGED_SHOT_SCREEN_EFFECT_H
#define GLOBALS_CHARGED_SHOT_SCREEN_EFFECT_H
#include "common.h"

/* One entry of g_charged_shot_screen_effect: ScreenEffect. */
typedef struct ChargedShotScreenEffect {
    /* 0x000 */ s32 enabled;
    /* 0x004 */ u32 color;
    /* 0x008 */ u64 command;
} ChargedShotScreenEffect;

#endif
