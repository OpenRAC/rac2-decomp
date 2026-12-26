#include "common.h"
#include "structs/ui.h"

/* func_00336548 is a unit of its own: -ffast-math turns its clamp into retail's min.s, and
   -G8 gives the $gp load of D_001AD9E8. The size pointer is read again for the clamp's
   right-hand side and both size components are read before the second limit conversion,
   which lets GCSE replace that reload with retail's register copy. */


extern int g_progress_bar_context;

extern void gfx_draw_screen_rectangle(int, int, int, int, int, void *);

/* Clamps the bar's width to its limit, then draws the full background and the clamped fill. */
void bar_draw(UiBar *bar) {
    float x, y, width, height, right;
    int colors[2], bottom, context, x0, y0;

    if (*bar->base.visible == 0.0f) return;
    x = ((float *)bar->base.position)[0];
    y = ((float *)bar->base.position)[1];
    context = g_progress_bar_context;
    ((float *)bar->base.scale)[0] = ((float *)bar->base.scale)[0] > (float)(unsigned int)bar->width ? (float)(unsigned int)bar->width : ((float *)bar->base.scale)[0];
    y0 = (int)y;
    x0 = (int)x;
    width = ((float *)bar->base.scale)[0];
    height = ((float *)bar->base.scale)[1];
    colors[1] = colors[0] = bar->back_color;
    right = x + (float)(unsigned int)bar->width;
    bottom = (int)(y + height);
    gfx_draw_screen_rectangle(x0, y0, (int)right, bottom, context, colors);
    colors[0] = ((int *)bar->base.colors)[0];
    colors[1] = ((int *)bar->base.colors)[1];
    gfx_draw_screen_rectangle((int)x, (int)y, (int)(x + width), bottom, context, colors);
}
