#ifndef GLOBALS_HEALTH_DRAIN_ENTRY_H
#define GLOBALS_HEALTH_DRAIN_ENTRY_H
#include "common.h"

/* One entry of g_health_drain_table: frames cost per mode id. */
typedef struct HealthDrainEntry {
    /* 0x000 */ f32 cost;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ s32 frames;
    /* 0x00C */ f32 unk_00C;
} HealthDrainEntry;

#endif
