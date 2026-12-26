#ifndef GLOBALS_EFFECT_PARAMS_ENTRY_H
#define GLOBALS_EFFECT_PARAMS_ENTRY_H
#include "common.h"

/* One entry of g_effect_params_table: ticks scale per mode id. */
typedef struct EffectParamsEntry {
    /* 0x000 */ f32 scale;
    /* 0x004 */ s32 ticks;
    /* 0x008 */ u8 pad_008[0x8];
} EffectParamsEntry;

#endif
