#ifndef GLOBALS_PARTICLE_EFFECT_SLOTS_H
#define GLOBALS_PARTICLE_EFFECT_SLOTS_H
#include "common.h"

/* One entry of g_particle_l01_effect_slots: ParticleEffectSlot array. */
typedef struct ParticleEffectSlots {
    /* 0x000 */ s8 unk_000[24];
    /* 0x018 */ char *target;
    /* 0x01C */ s8 end[20];
} ParticleEffectSlots;

#endif
