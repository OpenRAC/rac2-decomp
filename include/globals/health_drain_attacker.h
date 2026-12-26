#ifndef GLOBALS_HEALTH_DRAIN_ATTACKER_H
#define GLOBALS_HEALTH_DRAIN_ATTACKER_H
#include "common.h"

/* One entry of g_health_drain_attacker: attacker struct pointer. */
typedef struct HealthDrainAttacker {
    /* 0x000 */ u8 pad_000[0xB8];
    /* 0x0B8 */ s32 owner;
} HealthDrainAttacker;

#endif
