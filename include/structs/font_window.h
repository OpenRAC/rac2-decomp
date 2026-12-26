#ifndef STRUCTS_FONT_WINDOW_H
#define STRUCTS_FONT_WINDOW_H

#include "common.h"

enum FontWindowFlags {
    FONT_WINDOW_CENTER_X = 0x1, /* each line has its middle at x */
    FONT_WINDOW_CENTER_Y = 0x2, /* the text has its middle at y */
    FONT_WINDOW_MEASURE = 0x4, /* draws nothing, only sets text_width and text_height */
    FONT_WINDOW_SUBPIXEL = 0x8 /* adds x_part and y_part to the place */
};

/* A box for text of more than one line (FontPrintWindow). rac1-decomp's record (GPL-3.0). */
typedef struct FontWindow {
    s16 top; /* 0x00 */
    s16 bottom;
    s16 left; /* 0x04 */
    s16 right;
    s16 x; /* 0x08: where a line starts, or its middle */
    s16 y; /* 0x0A */
    s16 text_width; /* 0x0C: set by the print function */
    s16 text_height; /* 0x0E */
    s16 line_height; /* 0x10 */
    u16 flags; /* 0x12 */
    s16 x_part; /* 0x14: in 1/16 of a pixel */
    s16 y_part; /* 0x16 */
} FontWindow;

#endif /* STRUCTS_FONT_WINDOW_H */
