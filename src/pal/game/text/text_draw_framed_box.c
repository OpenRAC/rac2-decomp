#include "common.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/render.h"
#include "globals/screen_width.h"

/* Text box laid out by text_panel_init/msg_box_init_state: text at +0xA8, its line table at +0x1D8. */

extern int sprintf(char *, char *, ...); /* formats into a buffer */
extern char g_str_framed_box_fmt_single_spaced[], g_str_framed_box_fmt_double_spaced[], g_str_framed_box_fmt_single_plain[], g_str_framed_box_fmt_double_plain[];
extern char g_str_framed_box_fmt_single_short[], g_str_framed_box_fmt_double_short[], g_str_string_format[];
extern ScreenWidth g_screen_width __attribute__((sda));
extern void text_box_draw_frame_pal(char *, unsigned int, unsigned int, float, float, float, float);

/* a bump/free-list allocator. `p` (the parameter, moved to `$a1`) is a six-word */

/* Formats text (with up to three extra strings) into a buffer, lays it out in the box with the
   font routine chosen by mode, optionally centres the box vertically on the screen, then draws a
   padded backing rectangle and frame behind it and lays the text out again on top. */
void text_draw_framed_box_pal(UiTextBox *object, short *box, int style, char *text, int mode,
                   int center, int length, int single, char *first, char *second, int third)
{
    char buffer[768];
    int flags = box[9];
    int top, bottom, left, right;
    int halfWidth, halfHeight;
    int x, y;

    box[9] |= 3;
    if (first) {
        if (second) {
            if (third) {
                if (single) sprintf(buffer, g_str_framed_box_fmt_single_spaced, text, 1, first, 1, second);
                else sprintf(buffer, g_str_framed_box_fmt_double_spaced, text, 1, 1, first, 1, second);
            } else {
                if (single) sprintf(buffer, g_str_framed_box_fmt_single_plain, text, 1, first, second);
                else sprintf(buffer, g_str_framed_box_fmt_double_plain, text, 1, 1, first, second);
            }
        } else {
            if (single) sprintf(buffer, g_str_framed_box_fmt_single_short, text, 1, first);
            else sprintf(buffer, g_str_framed_box_fmt_double_short, text, 1, 1, first);
        }
    } else {
        sprintf(buffer, g_str_string_format, text);
    }
    box[9] |= 4;
    switch (mode) {
    case 0: text_draw_window_medium(box, style, buffer, length); break;
    case 1: text_draw_window_small(box, style, buffer, length); break;
    case 2: text_draw_window_large(box, style, buffer, length); break;
    }
    if (center) {
        int height = (unsigned short)box[7];
        int newTop = (g_screen_width.height - (short)height) >> 1;
        int middle = newTop + ((short)height >> 1);

        box[1] = newTop + height;
        box[5] = middle;
        box[0] = newTop;
    }
    switch (mode) {
    case 0: text_draw_window_medium(box, style, buffer, length); break;
    case 1: text_draw_window_small(box, style, buffer, length); break;
    case 2: text_draw_window_large(box, style, buffer, length); break;
    }
    halfWidth = (box[6] >> 1) + 10;
    halfHeight = (box[7] >> 1) + 5;
    box[9] &= ~4;
    x = box[4];
    y = box[5];
    top = y - halfHeight;
    left = x - halfWidth;
    right = x + halfWidth;
    bottom = y + halfHeight;
    gfx_draw_rounded_box(top, bottom, left, right, 96, 0x60442D00);
    text_box_draw_frame_pal(object, 96, 0x55F0C070, (float)top, (float)bottom, (float)left, (float)right);
    switch (mode) {
    case 0: text_draw_window_medium(box, style, buffer, length); break;
    case 1: text_draw_window_small(box, style, buffer, length); break;
    case 2: text_draw_window_large(box, style, buffer, length); break;
    }
    box[9] = flags;
}

extern int sprintf(char *, char *, ...);
