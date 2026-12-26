#ifndef GLOBALS_EXTRA_RESET_ENTRY_H
#define GLOBALS_EXTRA_RESET_ENTRY_H
#include "common.h"

/* One entry of g_extra_reset_records: reset records word zeroed. */
typedef struct ExtraResetEntry {
    /* 0x000 */ u8 pad_000[0x24];
    /* 0x024 */ u32 unk_024;
    /* 0x028 */ u8 pad_028[0x8];
} ExtraResetEntry;

#endif
