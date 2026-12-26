#ifndef GLOBALS_TARGET_SLOT_ENTRY_H
#define GLOBALS_TARGET_SLOT_ENTRY_H
#include "common.h"

/* One entry of g_target_slot_table: TargetSlot array. */
typedef struct TargetSlotEntry {
    /* 0x000 */ u8 pad_000[0x38];
    /* 0x038 */ u8 *owner;
    /* 0x03C */ u8 pad_03C[0x4];
} TargetSlotEntry;

#endif
