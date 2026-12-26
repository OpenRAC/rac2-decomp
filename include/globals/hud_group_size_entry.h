#ifndef GLOBALS_HUD_GROUP_SIZE_ENTRY_H
#define GLOBALS_HUD_GROUP_SIZE_ENTRY_H
#include "common.h"

/* One entry of g_hud_group_size_table: group sizes table. */
typedef struct HudGroupSizeEntry {
    /* 0x000 */ u8 unk_000[20];
    /* 0x014 */ s32 ends_b[8];
    /* 0x034 */ s32 ends_a[16];
    /* 0x074 */ s32 bank_bases[8];
} HudGroupSizeEntry;

#endif
