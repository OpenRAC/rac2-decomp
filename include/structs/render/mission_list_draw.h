#ifndef STRUCTS_RENDER_MISSION_LIST_DRAW_H
#define STRUCTS_RENDER_MISSION_LIST_DRAW_H

#include "common.h"

typedef struct {
    u16 top, bottom, left, right, x, y, width, height, line, flags, extra0, extra1;
} TextBox;

typedef struct {
    char pad0[0x18];
    int x, y, width, height;       
    char pad1[0x30 - 0x28];
    int selected[29];              
    int scroll;                    
} Menu;

#endif
