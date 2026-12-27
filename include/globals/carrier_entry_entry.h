#ifndef GLOBALS_CARRIER_ENTRY_ENTRY_H
#define GLOBALS_CARRIER_ENTRY_ENTRY_H
#include "common.h"

/* One entry of g_race_challenge_table_l11: flags per entry. */
typedef struct CarrierEntryEntry {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 flags;
    /* 0x008 */ u8 pad_008[0x38];
} CarrierEntryEntry;

#endif
