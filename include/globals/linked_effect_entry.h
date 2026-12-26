#ifndef GLOBALS_LINKED_EFFECT_ENTRY_H
#define GLOBALS_LINKED_EFFECT_ENTRY_H
#include "common.h"

/* One entry of g_linked_effect_records: 128 byte records. */
typedef struct LinkedEffectEntry {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ u8 pad_040[0x30];
    /* 0x070 */ s8 rotation[16];
} LinkedEffectEntry;

#endif
