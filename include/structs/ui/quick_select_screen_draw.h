#ifndef STRUCTS_UI_QUICK_SELECT_SCREEN_DRAW_H
#define STRUCTS_UI_QUICK_SELECT_SCREEN_DRAW_H

#include "common.h"

typedef struct {
    char reserved00[8];
    short adjustment;
    short reserved0A;
    void (*draw)(void *);
} DrawMethod;

#endif
