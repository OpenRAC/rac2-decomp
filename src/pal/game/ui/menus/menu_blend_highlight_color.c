#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"

/* menu_blend_highlight_color_pal, the PAL copy of menu_blend_highlight_color: the same C, with the frame count at 50 Hz. */
extern int g_menu_highlight_fade_frames __attribute__((sda));

/* Blends two menu colors by how far a highlight fade timer has run (PAL: 50 Hz timing). */
int menu_blend_highlight_color_pal(int start, int first, int second)
{
    float fraction;
    if (start < 0) start = 0;
    if (first == -1) first = (int)0x80FFA888;
    if (second == -1) second = (int)0x8020FFFF;
    if (PAL_FRAMES(g_menu_highlight_fade_frames) >= start)
        fraction = 1.0f - (float)(PAL_FRAMES(g_menu_highlight_fade_frames) - start) / (float)(PAL_FRAMES(g_menu_highlight_fade_frames));
    else
        fraction = 1.0f;
    return FastTweenColor(first, second, fraction);
}
