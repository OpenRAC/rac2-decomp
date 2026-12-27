#ifndef GLOBALS_PARTICLE_EFFECT_SLOTS_H
#define GLOBALS_PARTICLE_EFFECT_SLOTS_H

struct Moby;
#include "common.h"

/* One entry of g_health_drain_slots_l01: ParticleEffectSlot array. */
typedef struct ParticleEffectSlots {
    /* 0x000 */ s8 unk_000[24];
    /* 0x018 */ struct Moby *target;
    /* 0x01C */ s8 end[20];
} ParticleEffectSlots;

#endif
