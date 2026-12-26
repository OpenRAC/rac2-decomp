#ifndef GLOBALS_PARTICLE_EFFECT_SLOTS_DATA_H
#define GLOBALS_PARTICLE_EFFECT_SLOTS_DATA_H
#include "common.h"

/* One entry of g_particle_l00_effect_slots: 0x20-byte effect slots. */
typedef struct ParticleEffectSlotsData {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ u16 unk_010;
    /* 0x012 */ u16 unk_012;
    /* 0x014 */ u8 pad_014[0x4];
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ u8 pad_01C[0x4];
} ParticleEffectSlotsData;

#endif
