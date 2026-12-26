#ifndef GLOBALS_UNLOCK_ENTRY_SLOTS_H
#define GLOBALS_UNLOCK_ENTRY_SLOTS_H
#include "common.h"

/* One entry of g_unlock_entry_slots: slot fields set by unlock progress. */
typedef struct UnlockEntrySlots {
    /* 0x000 */ s16 unk_000;
    /* 0x002 */ s16 unk_002;
    /* 0x004 */ u8 pad_004[0x8];
} UnlockEntrySlots;

#endif
