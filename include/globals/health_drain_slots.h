#ifndef GLOBALS_HEALTH_DRAIN_SLOTS_H
#define GLOBALS_HEALTH_DRAIN_SLOTS_H
#include "common.h"

/* One entry of g_health_l00_drain_slots: 30 attached-effect slots (was gHealthDrainSlots_L00). */
typedef struct HealthDrainSlots {
    /* 0x000 */ s32 timer;
    /* 0x004 */ s32 first;
    /* 0x008 */ s32 second;
    /* 0x00C */ f32 phase;
    /* 0x010 */ f32 damage;
    /* 0x014 */ char *object;
    /* 0x018 */ s32 owner;
    /* 0x01C */ s32 hold;
} HealthDrainSlots;

#endif
