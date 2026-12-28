#include "common.h"
#include "game/render.h"

extern u64 GetEffectTextureDescriptor_jp(int);

extern int text_measure_width_third_set_2_jp(u8 *, int);
extern int text_measure_width_third_set_l00_jp(u8 *, int);
extern void text_draw_line_jp(int, int, u64, u8 *, int, u64, u8 *);
extern u8 g_font_glyphs_small[];

/* Draws right-aligned text ending at x, in the small font. */
void text_draw_right_aligned_small_l00_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_third_set_l00_jp(text, length);
    font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
}

int text_draw_centered_small_l00_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_third_set_l00_jp(text, length) >> 1;
    font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}

int text_draw_centered_small_3_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_third_set_2_jp(text, length) >> 1;
    font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}
