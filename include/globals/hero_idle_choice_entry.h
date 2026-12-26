#ifndef GLOBALS_HERO_IDLE_CHOICE_ENTRY_H
#define GLOBALS_HERO_IDLE_CHOICE_ENTRY_H
#include "common.h"

/* One entry of g_hero_idle_choice_table: ChoiceRecord[4] idle anim. */
typedef struct HeroIdleChoiceEntry {
    /* 0x000 */ u8 pad_000[0x50];
    /* 0x050 */ s32 selector;
    /* 0x054 */ u8 pad_054[0x4];
    /* 0x058 */ f32 weight;
    /* 0x05C */ u8 pad_05C[0x4];
    /* 0x060 */ s32 inactive;
    /* 0x064 */ u8 pad_064[0xC];
} HeroIdleChoiceEntry;

#endif
