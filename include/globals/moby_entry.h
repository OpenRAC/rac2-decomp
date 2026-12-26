#ifndef GLOBALS_MOBY_ENTRY_H
#define GLOBALS_MOBY_ENTRY_H
#include "common.h"

/* One entry of g_moby_l01_table: moby array, stride 0x100 (was gMobyTable_L01). */
typedef struct MobyEntry {
    /* 0x000 */ u8 unk_000[256];
} MobyEntry;

#endif
