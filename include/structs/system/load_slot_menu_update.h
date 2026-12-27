#ifndef STRUCTS_SYSTEM_LOAD_SLOT_MENU_UPDATE_H
#define STRUCTS_SYSTEM_LOAD_SLOT_MENU_UPDATE_H

#include "common.h"

typedef struct {
    char p00[0x30];
    int flags;
    char p34[0xC];
    int cursor;
} SaveMenu;

#endif
