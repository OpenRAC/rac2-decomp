#ifndef STRUCTS_SAVE_MENU_H
#define STRUCTS_SAVE_MENU_H

#include "common.h"

/* The save slot menu: its flags, the cursor and the step that it is in. */

typedef struct {
    char p00[0x30];
    int flags;
    char p34[0xC];
    int cursor;
    int f44;
    int f48;
    int stage;
} SaveMenu;

#endif
