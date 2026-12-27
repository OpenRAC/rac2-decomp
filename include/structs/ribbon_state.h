#ifndef STRUCTS_RIBBON_STATE_H
#define STRUCTS_RIBBON_STATE_H

#include "common.h"

/* How a ribbon scrolls and how wide it is. */

typedef struct {
    int timer;
    float rate;
    float scroll;
    int pad0C;
    float width0;
    float width1;
    float width2;
    float width3;
    u32 color0;
    u32 color1;
    u32 color2;
    u32 color3;
    float end[3];
    u32 color4;
} RibbonState;

#endif
