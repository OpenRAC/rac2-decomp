#ifndef GLOBALS_WATER_HEADER_SLOTS_H
#define GLOBALS_WATER_HEADER_SLOTS_H
#include "common.h"

/* One entry of g_water_header_slots: context.slots. */
typedef struct WaterHeaderSlots {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 offsets[2];
    /* 0x00C */ s32 size;
} WaterHeaderSlots;

#endif
