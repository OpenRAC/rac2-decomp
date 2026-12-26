#ifndef GLOBALS_MENU_FLAG_TARGET_ENTRY_H
#define GLOBALS_MENU_FLAG_TARGET_ENTRY_H
#include "common.h"

/* One entry of g_menu_flag_target_list: flags bit 4 set/clear. */
typedef struct MenuFlagTargetEntry {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ s32 flags;
} MenuFlagTargetEntry;

#endif
