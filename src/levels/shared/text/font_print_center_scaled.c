#include "common.h"
#include "game/render.h"

extern int text_draw_fixed(u8 *, int, float);
extern void FontPrintScaled(float, float, u64, u8 *, int, float, u64, u8 *);
extern u8 g_font_glyphs_large_l18[];

/* Draws a line of text centered on the given x position. */
void FontPrintCenterScaled(int x, int y, u64 color, u8 *text, int length, float scale) {
    float fx, fy;
    u64 texture;

    fx = x - (text_draw_fixed(text, length, scale) >> 1);
    fy = y;
    texture = GetEffectTextureDescriptor(3);
    FontPrintScaled(fx, fy, color, text, length, scale, texture, g_font_glyphs_large_l18);
}
