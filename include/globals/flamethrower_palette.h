#ifndef GLOBALS_FLAMETHROWER_PALETTE_H
#define GLOBALS_FLAMETHROWER_PALETTE_H
#include "common.h"

/* The record of g_particle_texture_table_l11: L11_Palette ids. */
typedef struct FlamethrowerPalette {
    /* 0x000 */ u8 pad_000[0x5C];
    /* 0x05C */ u8 *ids;
} FlamethrowerPalette;

#endif
