#ifndef GLOBALS_SCROLLING_TEXTURE_ENTRY_H
#define GLOBALS_SCROLLING_TEXTURE_ENTRY_H
#include "common.h"

/* One entry of g_scrolling_l09_texture_entries, g_scrolling_l09_texture_entries_gp. */
typedef struct ScrollingTextureEntry {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ f32 unk_030;
    /* 0x034 */ f32 unk_034;
    /* 0x038 */ u8 pad_038[0x8];
} ScrollingTextureEntry;

#endif
