#ifndef GLOBALS_PULSING_GLOW_RECORD_ALT_H
#define GLOBALS_PULSING_GLOW_RECORD_ALT_H
#include "common.h"

/* The record of g_pulsing_glow_record_alt, g_pulsing_glow_record_default: glow manipulator kind. */
typedef struct PulsingGlowRecordAlt {
    /* 0x000 */ u8 pad_000[0x1];
    /* 0x001 */ u8 initialized;
    /* 0x002 */ u8 pad_002[0x1E];
    /* 0x020 */ f32 scale[3];
} PulsingGlowRecordAlt;

#endif
