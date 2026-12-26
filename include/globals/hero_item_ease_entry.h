#ifndef GLOBALS_HERO_ITEM_EASE_ENTRY_H
#define GLOBALS_HERO_ITEM_EASE_ENTRY_H
#include "common.h"

/* One entry of g_hero_item_eases: HeroItemEase array. */
typedef struct HeroItemEaseEntry {
    /* 0x000 */ u8 pad_000[0xA0];
    /* 0x0A0 */ s16 joint;
    /* 0x0A2 */ u8 pad_0A2[0xE];
} HeroItemEaseEntry;

#endif
