#include "common.h"

extern u8 g_font_glyphs_small[];

extern void FontPrintScaled_kr(float, float, u64, u8 *, int, float, u64, u8 *);
extern void FontPrintWindowScaled_kr(u16 *, u64, u8 *, int, float, u64, u8 *);

/* Draws scaled text with a font texture that the caller already has. The font is always the small one. */
void text_draw_scaled_with_texture_kr(float x, float y, u64 color, u8 *text, int length, float scale, u64 texture)
{
    FontPrintScaled_kr(x, y, color, text, length, scale, texture, g_font_glyphs_small);
}

/* Draws scaled text inside a text box with a font texture that the caller already has. */
void text_draw_window_with_texture_kr(u16 *box, u64 color, u8 *text, int length, float scale, u64 texture)
{
    FontPrintWindowScaled_kr(box, color, text, length, scale, texture, g_font_glyphs_small);
}
