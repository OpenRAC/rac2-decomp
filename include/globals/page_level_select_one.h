#ifndef GLOBALS_PAGE_LEVEL_SELECT_ONE_H
#define GLOBALS_PAGE_LEVEL_SELECT_ONE_H
#include "common.h"

/* The record of g_page_level_select_one: MenuPage pause compare. */
typedef struct PageLevelSelectOne {
    /* 0x000 */ u8 pad_000[0xE8];
    /* 0x0E8 */ void *focus;
} PageLevelSelectOne;

#endif
