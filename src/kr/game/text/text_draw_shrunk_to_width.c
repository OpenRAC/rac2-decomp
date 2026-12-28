#include "common.h"

extern void DrawCenteredScaledText_kr(int, int, u64, u8 *, int, float);
extern float text_fit_scale_to_width_kr(u8 *, int, int, float);

/* text_draw_centered_small_scaled_us2, shrunk to fit: text_fit_scale_to_width_us2 gives the scale that brings the
 * text down to max_width, no smaller than min_scale. min_scale stays in its register
 * for that call, so no instruction moves it. */
void text_draw_shrunk_to_width_kr(int x, int y, u64 color, u8 *text, int length, int max_width, float min_scale) {
    DrawCenteredScaledText_kr(x, y, color, text, length, text_fit_scale_to_width_kr(text, length, max_width, min_scale));
}
