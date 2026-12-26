#ifndef GLOBALS_HEALTH_DRAIN_SLOTS_DATA_H
#define GLOBALS_HEALTH_DRAIN_SLOTS_DATA_H
#include "common.h"

/* One entry of g_health_drain_slots: 30 drain slots (was gHealthDrainSlots_00237800). */
typedef struct HealthDrainSlotsData {
    /* 0x000 */ s32 timer;
    /* 0x004 */ s32 color;
    /* 0x008 */ s32 alpha;
    /* 0x00C */ f32 zero;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ char *object;
    /* 0x01C */ s32 state;
    /* 0x020 */ s32 owner;
    /* 0x024 */ s32 active;
    /* 0x028 */ u8 pad_028[0x8];
} HealthDrainSlotsData;

#endif
