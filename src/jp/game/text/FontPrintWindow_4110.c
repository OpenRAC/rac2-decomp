#include "common.h"
#include "enums/game_mode.h"
#include "game/render.h"
#include "game/text.h"
#include "structs/text/japanese_font.h"

extern int text_measure_width_small_jp(void *text, int length, void *glyphs);

extern int g_screen_flag_enabled __attribute__((nosda));
extern int g_screen_flag_enabled_gp SDATA(D_001B1668);
extern int g_text_color_table[8] __attribute__((sda));
extern void FontPrintScaled_jp(float, float, u64, u8 *, int, float, u64, JapaneseGlyph *);
extern void text_draw_line_jp(int, int, u64, u8 *, int, u64, JapaneseGlyph *);
extern int g_current_game_mode __attribute__((section(".sdata")));
extern int g_text_flag_enabled __attribute__((sda));
extern int g_screen_width __attribute__((nosda));
extern int g_screen_height __attribute__((nosda));

struct FontWindow {
    short y_min, y_max, x_min, x_max, x_anchor, y_start;
    short out_w, out_h, line_h;
    unsigned short flags;
    short x_sub, y_sub;
};

/* Adapted from RAC1 draw.c FontPrintWindow (GPL-3.0). Unlike FontPrintWindow of the USA release it keeps up
   to 80 lines, reads a color code at the wrap point, and leaves the scissor alone when the window has flag 0x10. */

/* Breaks text into lines and draws it inside a window. */
void FontPrintWindow_4110_jp(unsigned short *window_arg, u64 color, u8 *text_arg, int max_chars, u64 shadow, JapaneseGlyph *glyphs)
{
    struct FontWindow *win = (struct FontWindow *)window_arg;
    unsigned char *text = (unsigned char *)text_arg;
    short line_start[80];
    short line_end[80];
    short line_color[80];
    int wrap_width, line, i, break_pos, width, color_index;
    int k, y, advance;

    if (g_current_game_mode != GAME_MODE_MOVIE && !(win->flags & 0x10))
        VU1_setScissor(win->x_min, win->x_max - 1, win->y_min, win->y_max - 1);
    g_text_flag_enabled = 1;
    if ((win->flags ^ 1) & 1) {
        wrap_width = win->x_max - win->x_anchor;
    } else {
        int anchor_x = win->x_anchor;
        int right_space = win->x_max - anchor_x;
        wrap_width = anchor_x - win->x_min;
        if (right_space < wrap_width)
            wrap_width = right_space;
        wrap_width = wrap_width * 2;
    }
    line = 0;
    color_index = 0;
    i = 0;
    while (i != max_chars && text[i] != 0 && line < 79) {
        line_start[line] = i;
        line_color[line] = color_index;
        width = 0;
        break_pos = i;
        while (width < wrap_width) {
            if (text[i] == 0x20 || text[i] < 0x10)
                break_pos = i;
            if (g_screen_flag_enabled != 0 && (unsigned char)(text[i] - 8) < 8)
                color_index = text[i] - 8;
            if (text[i] < 2)
                break;
            advance = glyphs[text[i]].advance;
            i++;
            if (advance != 0)
                width += advance;
        }
        if (g_screen_flag_enabled_gp != 0 && width >= wrap_width) {
            if (text[i] >= 8) {
                if (text[i] < 0x10)
                    color_index = text[i] - 8;
            }
        }
        line_end[line] = break_pos;
        if ((short)break_pos == line_start[line])
            line_end[line] = i;
        i = line_end[line];
        if (text[i] == 0x20 || text[i] < 0x10)
            line_end[line] = line_end[line] - 1;
        line++;
        if (text[i] == 0)
            break;
        i++;
    }

    {
        struct FontWindow *dw = win;
        int line_length, w;
        dw->out_w = 0;
        y = dw->y_start;
        dw->out_h = line * dw->line_h;
        if (dw->flags & 2)
            y -= (line * dw->line_h) >> 1;
        for (k = 0; k < line; k++, y += dw->line_h) {
            if (y + dw->line_h < dw->y_min)
                continue;
            if (dw->y_max < y)
                continue;
            line_length = line_end[k] - line_start[k] + 1;
            if (max_chars > 0 && line_length > max_chars)
                line_length = max_chars;
            w = text_measure_width_small_jp(text + line_start[k], line_length, glyphs);
            if (dw->out_w < w)
                dw->out_w = w;
            if (!(dw->flags & 4)) {
                g_text_color_table[0] = color;
                if (dw->flags & 8) {
                    float fx;
                    if (dw->flags & 1)
                        fx = (dw->x_anchor - (w >> 1)) + dw->x_sub * 0.0625f;
                    else
                        fx = dw->x_anchor + dw->x_sub * 0.0625f;
                    FontPrintScaled_jp(fx, y + dw->y_sub * 0.0625f, (long)g_text_color_table[line_color[k]],
                                      text + line_start[k], line_length, 1.0f, shadow, glyphs);
                } else if (dw->flags & 1) {
                    text_draw_line_jp(dw->x_anchor - (w >> 1), y, (long)g_text_color_table[line_color[k]],
                                      text + line_start[k], line_length, shadow, glyphs);
                } else {
                    text_draw_line_jp(dw->x_anchor, y, (long)g_text_color_table[line_color[k]],
                                      text + line_start[k], line_length, shadow, glyphs);
                }
            }
            if (max_chars > 0) {
                max_chars -= line_length;
                if (max_chars <= 0)
                    break;
            }
        }
    }
    g_text_flag_enabled = 0;
    if (g_current_game_mode != GAME_MODE_MOVIE && !(win->flags & 0x10))
        VU1_setScissor(0, g_screen_width - 1, 0, g_screen_height - 1);
}
