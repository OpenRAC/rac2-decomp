#ifndef GLOBALS_HUD_ELEMENTS_H
#define GLOBALS_HUD_ELEMENTS_H
#include "common.h"

/* One entry of g_hud_elements: 13 element records (was gHudElements). */
typedef struct HudElements {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ u8 pad_008[0x10];
    /* 0x018 */ void *update;
    /* 0x01C */ u8 pad_01C[0x4];
    /* 0x020 */ s32 unk_020;
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ u8 pad_028[0x3C];
    /* 0x064 */ s32 key;
    /* 0x068 */ u8 pad_068[0x4];
    /* 0x06C */ s32 unk6_C;
    /* 0x070 */ u8 pad_070[0xC];
    /* 0x07C */ s32 unk7_C;
    /* 0x080 */ u8 pad_080[0x10];
} HudElements;

#endif
