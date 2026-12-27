#include "common.h"
#include "structs/ui_us2.h"
#include "game/render.h"
#include "game/ui.h"

extern u64 GetEffectTextureDescriptor_us2(int);
extern void FontPrintScaled_us2(float, float, u64, u8 *, int, float, u64, u8 *);
extern float text_fit_scale_to_width_us2(u8 *, int, int, float);

/* label_draw_us2, the USA v2.00 copy of label_draw: the same C with a new start, which sets
   the mode word gfx_enable_screen_flag/gfx_disable_screen_flag write from +0x54, and with +0x48 set stores the
   fitted scale of text_fit_scale_to_width_us2 and turns it into a vertical offset for the text. */
/* Draws a text label widget, aligned left, centered or right, with the optional fitted-scale offset (v2.00 copy). */
void label_draw_us2(UiLabel *label)
{
    float drawX;
    float y;
    float offset;
    int textWidth;
    u64 texture;
    int color;
    float *scale;

    if (*(int *)((char *)label + 0x54) != 0) {
        gfx_enable_screen_flag();
    } else {
        gfx_disable_screen_flag();
    }
    offset = 0.0f;
    if (label->fits != 0) {
        *label->base.scale = text_fit_scale_to_width_us2(label->text, -1, label->max_width, label->full_scale);
        offset = 3.0f - (*label->base.scale - label->full_scale) * 10.0f;
    }
    if (*(float *)label->base.visible == 0.0f) {
        return;
    }
    if ((int)label->text == 0) {
        return;
    }
    textWidth = label_get_width(label);
    drawX = *(float *)label->base.position;
    switch (label->alignment) {
    case 0:
        break;
    case 1:
        drawX = drawX - (float)(textWidth >> 1);
        break;
    case 2:
        drawX = drawX - (float)textWidth;
        break;
    }
    y = *(float *)((char *)label->base.position + 4) + offset;
    color = *(int *)label->base.colors;
    scale = label->base.scale;
    texture = GetEffectTextureDescriptor_us2(label->style);
    FontPrintScaled_us2(drawX, y, color, label->text, textWidth, *scale, texture, label->font);
}
