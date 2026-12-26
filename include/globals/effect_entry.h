#ifndef GLOBALS_EFFECT_ENTRY_H
#define GLOBALS_EFFECT_ENTRY_H
#include "common.h"

/* One entry of g_effect_records: 24 records 0xB0 bytes. */
typedef struct EffectEntry {
    /* 0x000 */ f32 unk_000[38];
    /* 0x098 */ s32 timer;
    /* 0x09C */ char *owner;
    /* 0x0A0 */ s32 active;
    /* 0x0A4 */ u8 pad_0A4[0x4];
    /* 0x0A8 */ s32 dying;
    /* 0x0AC */ u8 pad_0AC[0x4];
} EffectEntry;

#endif
