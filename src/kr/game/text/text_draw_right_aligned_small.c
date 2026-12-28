#include "common.h"
#include "game/render.h"

extern u64 GetEffectTextureDescriptor_kr(int);

extern int text_measure_width_third_set_2_kr(u8 *, int);
extern int text_measure_width_large_3_kr(u8 *, int);
extern int text_measure_width_third_set_l00_kr(u8 *, int);
extern int text_measure_width_large_2_kr(u8 *, int);
extern void text_draw_line_kr(int, int, u64, u8 *, int, u64, u8 *);
extern u8 g_font_glyphs_small[];

/* Draws right-aligned text ending at x, in the small font. */
void text_draw_right_aligned_small_l00_kr(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_third_set_l00_kr(text, length);
    font = GetEffectTextureDescriptor_kr(1);
    text_draw_line_kr(x, y, style, text, length, font, g_font_glyphs_small);
}

void text_draw_right_aligned_small_kr(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_large_2_kr(text, length);
    font = GetEffectTextureDescriptor_kr(1);
    text_draw_line_kr(x, y, style, text, length, font, g_font_glyphs_small);
}

/* Draws text centered on x in the small font and returns where it starts. */
int text_draw_centered_small_kr(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_large_2_kr(text, length) >> 1;
    font = GetEffectTextureDescriptor_kr(1);
    text_draw_line_kr(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}

int text_draw_centered_small_2_kr(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_large_3_kr(text, length) >> 1;
    font = GetEffectTextureDescriptor_kr(1);
    text_draw_line_kr(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}

int text_draw_centered_small_l00_kr(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_third_set_l00_kr(text, length) >> 1;
    font = GetEffectTextureDescriptor_kr(1);
    text_draw_line_kr(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}

int text_draw_centered_small_3_kr(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_third_set_2_kr(text, length) >> 1;
    font = GetEffectTextureDescriptor_kr(1);
    text_draw_line_kr(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}
