#include "common.h"
#include "structs/ui_kr.h"
#include "game/render.h"
#include "game/ui.h"

extern u64 GetEffectTextureDescriptor_jp(int);
extern void text_draw_scaled_with_texture_jp(float, float, u64, u8 *, int, float, u64, u8 *);
extern float text_fit_scale_to_width_jp(u8 *, int, int, float);

/* Draws a text label widget, aligned left, centered or right, with the optional fitted-scale offset. */
void label_draw_jp(UiLabel *label)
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
        *label->base.scale = text_fit_scale_to_width_jp(label->text, -1, label->max_width, label->full_scale);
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
    texture = GetEffectTextureDescriptor_jp(label->style);
    text_draw_scaled_with_texture_jp(drawX, y, color, label->text, textWidth, *scale, texture, label->font);
}
