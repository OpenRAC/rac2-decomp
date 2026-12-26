#include "common.h"
#include "structs/ui_pal.h"

extern int label_get_width(void *);
extern unsigned long GetEffectTextureDescriptor(int);
extern void FontPrintScaled_pal(float x, float y, unsigned long color, char *text, int characterLimit,
        float scale, unsigned long texture, char *metrics);
extern float text_calc_fit_scale(char *text, int length, int maxWidth, float minScale);

/* func_PAL_00338770, the PAL copy of func_00336A78: the same C, with the text first shrunk to
   fit its maximum width by func_PAL_00280358 and moved by what the scale gave up. */
/* Draws a text label left, centre or right aligned, shrinking the text to fit its maximum width
 * (PAL version). */
void label_draw_pal(UiLabel *widget)
{
    float y_offset = 0.0f;
    float x;
    float y;
    int width;
    unsigned long texture;
    int color;
    char *position;
    char *scale;

    if (widget->fits != 0) {
        *widget->base.scale = text_calc_fit_scale(widget->text, -1, widget->max_width, widget->full_scale);
        y_offset = 3.0f - (*widget->base.scale - widget->full_scale) * 10.0f;
    }
    if (*(float *)widget->base.visible == 0.0f) {
        return;
    }
    if ((int)widget->text == 0) {
        return;
    }
    width = label_get_width(widget);
    x = *(float *)widget->base.position;
    switch (widget->alignment) {
    case 0:
        break;
    case 1:
        x = x - (float)(width >> 1);
        break;
    case 2:
        x = x - (float)width;
        break;
    }
    position = (char *)widget->base.position;
    scale = (char *)widget->base.scale;
    color = *(int *)widget->base.colors;
    y = *(float *)(position + 4) + y_offset;
    texture = GetEffectTextureDescriptor(*(int *)&widget->style);
    FontPrintScaled_pal(x, y, color, widget->text, width, *(float *)(scale), texture,
            widget->font);
}
