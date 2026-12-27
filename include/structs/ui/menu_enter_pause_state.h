#ifndef STRUCTS_UI_MENU_ENTER_PAUSE_STATE_H
#define STRUCTS_UI_MENU_ENTER_PAUSE_STATE_H

#include "common.h"

typedef struct {
    int a;
    int b;
    int *c;
    u8 pad[0x8C - 0xC];
    void (*init)(int);
    void (*upd)(void);
} Cutscene;

#endif
