#ifndef GLOBALS_MOBY_ENTRY_DATA_H
#define GLOBALS_MOBY_ENTRY_DATA_H
#include "common.h"

struct GroupSwitchVars;

/* One entry of g_moby_pool_start_l06: indexed by shifted moby index. */
typedef struct MobyEntryData {
    /* 0x000 */ u8 pad_000[0x68];
    /* 0x068 */ struct GroupSwitchVars *state;
    /* 0x06C */ u8 pad_06C[0x94];
} MobyEntryData;

#endif
