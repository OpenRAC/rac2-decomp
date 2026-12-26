#include "common.h"
#include "vector_math.h"

/* menu_blend_highlight_color_pal, the PAL copy of menu_blend_highlight_color: the same C, with the frame count at 50 Hz. */
extern int g_menu_highlight_fade_frames __attribute__((sda));

/* Blends two menu colors by how far a highlight fade timer has run (PAL: 50 Hz timing). */
int menu_blend_highlight_color_pal(int timer, int from_color, int to_color)
{
    float fraction;
    if (timer < 0) timer = 0;
    if (from_color == -1) from_color = (int)0x80FFA888u;
    if (to_color == -1) to_color = (int)0x8020FFFFu;
    if (((s32)(g_menu_highlight_fade_frames) * 5 + 2) / 6 >= timer)
        fraction = 1.0f - (float)(((s32)(g_menu_highlight_fade_frames) * 5 + 2) / 6 - timer) / (float)(((s32)(g_menu_highlight_fade_frames) * 5 + 2) / 6);
    else
        fraction = 1.0f;
    return FastTweenColor(from_color, to_color, fraction);
}
