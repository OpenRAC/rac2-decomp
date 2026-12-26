#ifndef GLOBALS_PARTICLE_TEXTURE_TABLE_H
#define GLOBALS_PARTICLE_TEXTURE_TABLE_H
#include "common.h"

/* The record of g_particle_texture_table: texture by flags index. */
typedef struct ParticleTextureTable {
    /* 0x000 */ u8 pad_000[0xD4];
    /* 0x0D4 */ u8 *unk_0D4;
    /* 0x0D8 */ u8 pad_0D8[0x94];
    /* 0x16C */ u8 *f16_c;
} ParticleTextureTable;

#endif
