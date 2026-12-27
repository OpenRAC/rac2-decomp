#ifndef STRUCTS_TEXT_WINDOW_H
#define STRUCTS_TEXT_WINDOW_H

#include "common.h"

/* A window with text, and the menu rows and panels that are drawn in it. */

/* RAC1's font window (pause.c struct TextRegion). */
typedef struct {
    short top, bottom, left, right;
    short anchor_x, anchor_y;
    short measured_width, rendered_height;
    short line_advance;
    unsigned short flags;
    short subpixel_x, subpixel_y;
} TextWindow;

typedef struct {
    short pad0[2];
    short type;
    short id;
    short pad8;
} MenuRow;
/* A menu panel: drawn as a texture rectangle (at its own position with flag 8 of the first
   flags word, else at the screen size in g_screen_adjust_offsets), or for modes 0 and 1 as a message. */
typedef struct {
    char pad0[0x10];
    unsigned int placement;
    char pad14[4];
    int x, y;
    int width, height;
    char pad28[0xC];
    unsigned int flags;
    int u_width, v_height;
    char pad40[4];
    int mode;
    int texture[2];
    int choice[2];
    int active;
} MenuPanel;

#endif
