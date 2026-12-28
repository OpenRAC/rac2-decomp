#include "common.h"
#include "structs/font_window.h"

extern void FontSetWindow(FontWindow *window, int top, int bottom, int left, int right, int x, int y, int line_height, int flags);
extern void text_draw_window_small(FontWindow *window, unsigned long long color, unsigned char *text, int count);

/* Word-wrapped text in a box; returns the height used. This version sets up a window for it. */
int text_print_wrapped_default_jp(int x, int y, int width, int height, unsigned long long color,
                      unsigned char *text, int count)
{
    FontWindow window;

    FontSetWindow(&window, y, y + height, x, x + width, x, y, 14, 0);
    text_draw_window_small(&window, color, text, count);
    return window.text_height;
}
