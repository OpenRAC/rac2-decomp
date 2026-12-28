#include "common.h"
#include "structs/moby.h"

#include "structs/hero.h"
#include "structs/vector.h"
extern int text_measure_width_small_3_kr(u8 *, int, float);

/* Returns the scale (at most 1.0, at least the minimum) that makes the text fit within the width limit. */
float text_fit_scale_to_width_kr(u8 *text, int length, int limit, float minimum) {
    float scale = 1.0f;
    int width;

    if (text != 0) {
        width = text_measure_width_small_3_kr(text, length, scale);
    } else {
        width = 0;
    }
    if (limit < width) {
        scale = (float)limit / (float)width;
        if (scale < minimum) {
            scale = minimum;
        }
    }
    return scale;
}

extern void text_draw_window_with_texture_kr(float);

/* Calls the scaled window text print with a scale of 1.0. */
void text_print_window_unit_scale_kr(void) {
    text_draw_window_with_texture_kr(1.0f);
}
