#ifndef GLOBALS_MOBY_ENTRY_H
#define GLOBALS_MOBY_ENTRY_H
#include "common.h"

/* One entry of g_moby_pool_start_l01: moby array, stride 0x100. */
typedef struct MobyEntry {
    /* 0x000 */ u8 bytes[256];
} MobyEntry;

#endif
