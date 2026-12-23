#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;
typedef unsigned long u64;
extern int g_screen_flag_enabled __attribute__((nosda));
extern int g_text_color_table[8] __attribute__((sda));
extern int measure_text_width(u8 *, int, u8 *);
extern void FontPrintScaled(u64, u8 *, int, u64, u8 *, float, float, float);
extern void text_draw_line(int, int, u64, u8 *, int, u64, u8 *);
extern int g_current_game_mode __attribute__((section(".sdata")));
extern int g_text_flag_enabled __attribute__((sda));
extern int g_screen_width __attribute__((nosda));
extern int g_screen_height __attribute__((nosda));
extern void gfx_set_scissor_clamped(int, int, int, int);

struct FontWindow {
    short y_min, y_max, x_min, x_max, x_anchor, y_start;
    short out_w, out_h, line_h;
    unsigned short flags;
    short x_sub, y_sub;
};

/* FontPrintWindow; adapted from RAC1 draw.c FontPrintWindow (GPL-3.0). */
/* Draws text inside a box. It splits the text into lines, then centers or aligns each line. */
void FontPrintWindow(unsigned short *window, u64 color, u8 *string, int max_chars, u64 font_texture, u8 *glyphs)
{
    struct FontWindow *win = (struct FontWindow *)window;
    unsigned char *text = (unsigned char *)string;
    short line_start[32];
    short line_end[32];
    short line_color[32];
    int wrap_width, full_width, line, i, break_pos, width, color_index, first_line_count, last_line_width, is_balanced;
    int k, y, advance;

    if (g_current_game_mode != 1)
        gfx_set_scissor_clamped(win->x_min, win->x_max - 1, win->y_min, win->y_max - 1);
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
    full_width = wrap_width;
    color_index = 0;
    is_balanced = 0;
    first_line_count = 0;
    last_line_width = 0;

    for (;;) {
        line = 0;
        i = 0;
        while (i != max_chars && text[i] != 0) {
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
                advance = ((signed char *)glyphs)[text[i] * 4 + 3];
                i++;
                if (advance != 0)
                    width += advance;
            }
            line_end[line] = break_pos;
            if ((short)break_pos == line_start[line])
                line_end[line] = i;
            i = line_end[line];
            if (text[i] == 0x20 || text[i] < 0x10)
                line_end[line] = line_end[line] - 1;
            line++;
            if (text[i] == 0) {
                last_line_width = width;
                break;
            }
            i++;
        }
        if (!is_balanced && line >= 2) {
            if (first_line_count == 0)
                first_line_count = line;
            if (first_line_count < line) {
                wrap_width = full_width;
                is_balanced = 1;
                continue;
            }
            if (last_line_width < wrap_width / 3) {
                wrap_width -= 16;
                continue;
            }
        }
        break;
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
            w = measure_text_width(text + line_start[k], line_length, glyphs);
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
                    FontPrintScaled((long)g_text_color_table[line_color[k]], text + line_start[k], line_length, font_texture, glyphs,
                                  fx, y + dw->y_sub * 0.0625f, 1.0f);
                } else if (dw->flags & 1) {
                    text_draw_line(dw->x_anchor - (w >> 1), y, (long)g_text_color_table[line_color[k]],
                                  text + line_start[k], line_length, font_texture, glyphs);
                } else {
                    text_draw_line(dw->x_anchor, y, (long)g_text_color_table[line_color[k]],
                                  text + line_start[k], line_length, font_texture, glyphs);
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
    if (g_current_game_mode != 1)
        gfx_set_scissor_clamped(0, g_screen_width - 1, 0, g_screen_height - 1);
}
