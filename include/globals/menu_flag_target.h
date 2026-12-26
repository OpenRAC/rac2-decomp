#ifndef GLOBALS_MENU_FLAG_TARGET_H
#define GLOBALS_MENU_FLAG_TARGET_H
#include "common.h"

/* One entry of g_menu_flag_target: flags bit 4 set/clear. */
typedef struct MenuFlagTarget {
    /* 0x000 */ u8 unk_000[16];
    /* 0x010 */ s32 flags;
} MenuFlagTarget;

#endif
