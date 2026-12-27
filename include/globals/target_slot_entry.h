#ifndef GLOBALS_TARGET_SLOT_ENTRY_H
#define GLOBALS_TARGET_SLOT_ENTRY_H
#include "common.h"

struct Moby;

/* One entry of g_impact_queue_l09: TargetSlot array. */
typedef struct TargetSlotEntry {
    /* 0x000 */ u8 pad_000[0x38];
    /* 0x038 */ struct Moby *owner;
    /* 0x03C */ u8 pad_03C[0x4];
} TargetSlotEntry;

#endif
