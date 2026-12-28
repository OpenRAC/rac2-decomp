#include "common.h"

extern void DrawCenteredScaledText_jp(int, int, u64, u8 *, int, float);
extern float text_fit_scale_to_width_jp(u8 *, int, int, float);

/* the centred scaled text call, shrunk to fit: text_fit_scale_to_width_jp gives the scale that brings the
 * text down to max_width, no smaller than min_scale. min_scale stays in its register
 * for that call, so no instruction moves it. */
void text_draw_shrunk_to_width_jp(int x, int y, u64 color, u8 *text, int length, int max_width, float min_scale) {
    DrawCenteredScaledText_jp(x, y, color, text, length, text_fit_scale_to_width_jp(text, length, max_width, min_scale));
}
