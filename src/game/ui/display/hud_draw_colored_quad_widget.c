#include "common.h"
#include "structs/ui.h"


extern int g_hud_quad_enabled __attribute__((sda));

extern int g_hud_quad_color __attribute__((sda));

extern int GetIconFrame(int a, int b);

extern void hud_draw_sprite_gradient(int a, int b, int c, int d, int e, int *p);

/* Draws a coloured quad for a UI element if it is visible, using the element's colour and corner points. */
void icon_draw(UiIcon *widget)
{
    int colors[4];
    float visibility;

    visibility = *(float *)(int)widget->base.visible;
    if (visibility == 0.0f)
        return;
    if (g_hud_quad_enabled != 0)
        *(int *)*(int *)&widget->base.colors = (*(int *)(int)widget->base.colors & 0xff000000) | (g_hud_quad_color & 0x00ffffff);
    colors[0] = *(int *)(int)widget->base.colors;
    colors[1] = *(int *)(int)widget->base.colors;
    colors[2] = *(int *)(int)widget->base.colors;
    colors[3] = *(int *)(int)widget->base.colors;
    hud_draw_sprite_gradient(GetIconFrame((int)((float *)(int)widget->icon)[0], (int)((float *)(int)widget->icon)[1]),
             (int)((float *)(int)widget->base.position)[0], (int)((float *)(int)widget->base.position)[1],
             (int)((float *)(int)widget->base.scale)[0], (int)((float *)(int)widget->base.scale)[1], colors);
}
