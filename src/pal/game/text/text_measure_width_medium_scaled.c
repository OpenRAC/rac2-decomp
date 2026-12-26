#include "common.h"

extern u8 g_font_glyphs_medium[];

extern int text_measure_width_scaled(u8 *, int, u8 *, float);

/* PAL's own sibling of text_measure_width_small_scaled: the same scaled width, with the table of text_measure_width_medium. */
int text_measure_width_medium_scaled(u8 *text, int length, float scale) {
    return text_measure_width_scaled(text, length, g_font_glyphs_medium, scale);
}
