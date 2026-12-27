#ifndef GLOBALS_CHAIN_LINK_PALETTE_H
#define GLOBALS_CHAIN_LINK_PALETTE_H
#include "common.h"

/* The record of g_particle_texture_table_l02: ids table. */
typedef struct ChainLinkPalette {
    /* 0x000 */ u8 pad_000[0x5C];
    /* 0x05C */ u8 *ids;
    /* 0x060 */ u8 pad_060[0x18];
    /* 0x078 */ u8 *ids_078;
} ChainLinkPalette;

#endif
