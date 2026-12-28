#include "common.h"
#include "game/render.h"

extern u64 GetEffectTextureDescriptor_jp(int);

extern int text_measure_width_large_3_jp(u8 *, int);
extern int text_measure_width_large_2_jp(u8 *, int);
extern void text_draw_line_jp(int, int, u64, u8 *, int, u64, u8 *);
extern u8 g_font_glyphs_small[];

void text_draw_right_aligned_small_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_large_2_jp(text, length);
    font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
}

/* Draws text centered on x in the small font and returns where it starts. */
int text_draw_centered_small_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_large_2_jp(text, length) >> 1;
    font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}

int text_draw_centered_small_2_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font;
    x -= text_measure_width_large_3_jp(text, length) >> 1;
    font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
    return x;
}
