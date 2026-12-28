#include "common.h"

extern u8 g_font_glyphs_small[];

extern void FontPrintWindow_4110_jp(u16 *, u64, u8 *, int, float, u64, u8 *);

/* Draws scaled text inside a text box with a font texture that the caller already has. */
void text_draw_window_with_texture_jp(u16 *box, u64 color, u8 *text, int length, float scale, u64 texture)
{
    FontPrintWindow_4110_jp(box, color, text, length, scale, texture, g_font_glyphs_small);
}
