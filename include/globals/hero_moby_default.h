#ifndef GLOBALS_HERO_MOBY_DEFAULT_H
#define GLOBALS_HERO_MOBY_DEFAULT_H
#include "common.h"

/* One entry of g_hero_moby_default, g_load_slots: default base for equipment (was gHeroMoby_00152C00). */
typedef struct HeroMobyDefault {
    /* 0x000 */ struct Moby *object;
    /* 0x004 */ u8 pad_004[0x4];
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s16 pad0_c[2];
    /* 0x010 */ struct Moby *hero;
    /* 0x014 */ struct Moby *companion;
    /* 0x018 */ s32 format;
    /* 0x01C */ u8 pad_01C[0x4];
    /* 0x020 */ s16 mode;
    /* 0x022 */ s16 frame;
    /* 0x024 */ s16 unk_024;
    /* 0x026 */ s16 skip;
    /* 0x028 */ s16 reset;
    /* 0x02A */ s16 active;
    /* 0x02C */ s16 flag;
    /* 0x02E */ s16 unk_02E;
    /* 0x030 */ s32 audio;
} HeroMobyDefault;

#endif
