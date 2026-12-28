#include "structs/gs_packet.h"
#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;

typedef unsigned long u64;

typedef int TI128 __attribute__((mode(TI)));

extern u8 g_font_glyphs_small[];

/* Measures how wide text will be in the small font. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_small_jp(unsigned char *text, int count) {
    return measure_text_width_jp(text, count, g_font_glyphs_small);
}

int text_measure_width_small_3_jp(unsigned char *text, int count) {
    return text_measure_width_small_2_jp(text, count, g_font_glyphs_small);
}

/* Measures how wide text will be in the large font. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_large_jp(unsigned char *text, int count) {
    return measure_text_width_jp(text, count, g_font_glyphs_small);
}

int text_measure_width_large_3_jp(unsigned char *text, int count) {
    return measure_text_width_jp(text, count, g_font_glyphs_small);
}

int text_measure_width_large_2_jp(unsigned char *text, int count) {
    return measure_text_width_jp(text, count, g_font_glyphs_small);
}

/* Measures how wide text will be in the small font at a given size. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_small_scaled_jp(unsigned char *text, int count) {
    return text_measure_width_small_2_jp(text, count, g_font_glyphs_small);
}

extern u64 GetEffectTextureDescriptor_jp(int);
extern void text_draw_line_jp(int, int, u64, u8 *, int, u64, u8 *);

/* Draws text in the small font at the given screen position. */
void text_draw_small_jp(int x, int y, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor_jp(1);
    text_draw_line_jp(x, y, style, text, length, font, g_font_glyphs_small);
}

extern void FontPrintWindow_4110_jp(unsigned short *, u64, u8 *, int, u64, u8 *);

/* Draws word-wrapped text inside a text box using the small font. */
void text_draw_window_small_jp(unsigned short *layout, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor_jp(1);
    FontPrintWindow_4110_jp(layout, style, text, length, font, g_font_glyphs_small);
}

void text_draw_window_small_2_jp(unsigned short *layout, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor_jp(1);
    FontPrintWindow_4110_jp(layout, style, text, length, font, g_font_glyphs_small);
}
