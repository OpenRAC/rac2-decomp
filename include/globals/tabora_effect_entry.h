#ifndef GLOBALS_TABORA_EFFECT_ENTRY_H
#define GLOBALS_TABORA_EFFECT_ENTRY_H
#include "common.h"

/* One entry of g_tabora_effect_entries: TaboraEffectEntry array. */
typedef struct TaboraEffectEntry {
    /* 0x000 */ f32 position[4];
    /* 0x010 */ s32 frame;
    /* 0x014 */ f32 radius;
    /* 0x018 */ f32 shake;
    /* 0x01C */ u8 pad_01C[0x4];
} TaboraEffectEntry;

#endif
