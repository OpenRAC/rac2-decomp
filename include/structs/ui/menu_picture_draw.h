#ifndef STRUCTS_UI_MENU_PICTURE_DRAW_H
#define STRUCTS_UI_MENU_PICTURE_DRAW_H

#include "common.h"

typedef struct {
    char pad0[0x48];
    MenuRow *rows;
} MenuRows;

typedef struct {
    char pad0[0xE8];
    MenuRows *rows;
} MenuOwner;

#endif
