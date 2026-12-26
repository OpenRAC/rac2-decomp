#ifndef GLOBALS_MENU_RESET_BLOCKS_H
#define GLOBALS_MENU_RESET_BLOCKS_H
#include "common.h"

/* One entry of g_menu_reset_blocks: ResetBlock active array. */
typedef struct MenuResetBlocks {
    /* 0x000 */ u8 pad_000[0x50];
    /* 0x050 */ s32 active;
    /* 0x054 */ u8 pad_054[0x2C];
} MenuResetBlocks;

#endif
