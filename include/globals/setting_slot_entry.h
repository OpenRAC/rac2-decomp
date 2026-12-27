#ifndef GLOBALS_SETTING_SLOT_ENTRY_H
#define GLOBALS_SETTING_SLOT_ENTRY_H
#include "common.h"

/* One entry of g_health_drain_slots_l00: SettingSlot[30] active. */
typedef struct SettingSlotEntry {
    /* 0x000 */ u8 pad_000[0x18];
    /* 0x018 */ s32 active;
    /* 0x01C */ u8 pad_01C[0x14];
} SettingSlotEntry;

#endif
