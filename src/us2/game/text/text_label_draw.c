#include "common.h"
#include "structs/ui_us2.h"


extern int label_get_width(void *);
extern u64 tex_get_effect_descriptor_us2(int);
extern void text_draw_scaled_us2(float, float, u64, u8 *, int, float, u64, u8 *);
extern float text_fit_scale_to_width_us2(u8 *, int, int, float);
extern void gfx_enable_screen_flag(void);
extern void gfx_disable_screen_flag(void);

/* func_US2_003378A0, the USA v2.00 copy of func_00336A78: the same C with a new start, which sets
   the mode word func_0027F110/func_0027F120 write from +0x54, and with +0x48 set stores the
   fitted scale of func_US2_002804C0 and turns it into a vertical offset for the text. */
/* Draws a text label widget, aligned left, centered or right, with the optional fitted-scale offset (v2.00 copy). */
void label_draw_us2(UiLabel *widget)
{
    float x;
    float y;
    float offset;
    int width;
    u64 texture;
    int color;
    float *scale;

    if (*(int *)((char *)widget + 0x54) != 0) {
        gfx_enable_screen_flag();
    } else {
        gfx_disable_screen_flag();
    }
    offset = 0.0f;
    if (widget->fits != 0) {
        *widget->base.scale = text_fit_scale_to_width_us2(widget->text, -1, widget->max_width, widget->full_scale);
        offset = 3.0f - (*widget->base.scale - widget->full_scale) * 10.0f;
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
    y = *(float *)((char *)widget->base.position + 4) + offset;
    color = *(int *)widget->base.colors;
    scale = widget->base.scale;
    texture = tex_get_effect_descriptor_us2(*(int *)&widget->style);
    text_draw_scaled_us2(x, y, color, widget->text, width, *scale, texture, widget->font);
}
