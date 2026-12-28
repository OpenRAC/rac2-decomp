#include "common.h"
#include "structs/font_window.h"

extern void FontSetWindow(FontWindow *window, int top, int bottom, int left, int right, int x, int y, int line_height, int flags);
extern void text_draw_window_small(FontWindow *window, unsigned long long color, unsigned char *text, int count);

/* Word-wrapped text in a box; returns the height used. The Korean version sets up a window for it. */
int text_print_wrapped_default_kr(int x, int y, int width, int height, unsigned long long color,
                      unsigned char *text, int count)
{
    FontWindow window;

    FontSetWindow(&window, y, y + height, x, x + width, x, y, 18, 0);
    text_draw_window_small(&window, color, text, count);
    return window.text_height;
}
