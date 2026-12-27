#ifndef STRUCTS_PAGE_MENU_H
#define STRUCTS_PAGE_MENU_H

#include "common.h"

/* A menu page with one choice for each line. */

typedef struct {
    u8 pad[0x30];
    int selection[28];      /* 0x30: selected row per page */
    int count;              /* 0xA0: rows on the current page */
} PageMenu;

#endif
