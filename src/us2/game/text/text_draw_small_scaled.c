#include "common.h"

extern u64 GetEffectTextureDescriptor_us2(int);
extern void FontPrintScaled_us2(float, float, u64, u8 *, int, float, u64, u8 *);
extern u8 g_font_glyphs_small[];

/* Draws a string in the small font at a float position and scale. text_draw_small_scaled_us2 has no USA v1.01 twin: a wrapper like text_draw_right_aligned_small that draws at a float
   position and scale through FontPrintScaled_us2, without subtracting the text width. */
void text_draw_small_scaled_us2(float x, float y, u64 color, u8 *text, int length, float scale) {
    u64 texture;

    texture = GetEffectTextureDescriptor_us2(1);
    FontPrintScaled_us2(x, y, color, text, length, scale, texture, g_font_glyphs_small);
}
