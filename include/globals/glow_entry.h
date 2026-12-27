#ifndef GLOBALS_GLOW_ENTRY_H
#define GLOBALS_GLOW_ENTRY_H
#include "common.h"

/* One entry of g_big_head_manipulator_l00, g_glow_records_l00: glow_record. */
typedef struct GlowEntry {
    /* 0x000 */ u8 pad_000[0x1];
    /* 0x001 */ u8 initialized;
    /* 0x002 */ u8 pad_002[0x1E];
    /* 0x020 */ f32 scale[3];
    /* 0x02C */ u8 pad_02C[0x14];
} GlowEntry;

#endif
