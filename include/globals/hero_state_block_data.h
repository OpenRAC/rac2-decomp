#ifndef GLOBALS_HERO_STATE_BLOCK_DATA_H
#define GLOBALS_HERO_STATE_BLOCK_DATA_H
#include "common.h"

/* The record of g_hero_l03: hero state. */
typedef struct HeroStateBlockData {
    /* 0x000 */ u8 pad_000[0x80];
    /* 0x080 */ f32 position[4];
} HeroStateBlockData;

#endif
