#ifndef STRUCTS_UI_QUICK_SELECT_SCREEN_CONSTRUCT_H
#define STRUCTS_UI_QUICK_SELECT_SCREEN_CONSTRUCT_H

#include "common.h"

/* a menu's state: the selected entry's column and page, a flag and the entry's value */
typedef struct {
    char reserved00[0x814];
    int column;
    int page;
    int flag;
    int value;
} MenuState;

#endif
