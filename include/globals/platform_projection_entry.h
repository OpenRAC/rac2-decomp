#ifndef GLOBALS_PLATFORM_PROJECTION_ENTRY_H
#define GLOBALS_PLATFORM_PROJECTION_ENTRY_H
#include "common.h"

/* One entry of D_L14_001B268C_gp, g_platform_projection_table: Projection entries with height. */
typedef struct PlatformProjectionEntry {
    /* 0x000 */ u8 pad_000[0x38];
    /* 0x038 */ f32 height;
    /* 0x03C */ u8 pad_03C[0x44];
} PlatformProjectionEntry;

#endif
