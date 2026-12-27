#include "common.h"
#include "structs/ui_pal.h"
#include "game/render.h"
#include "game/ui.h"

extern void FontPrintScaled_pal(float x, float y, unsigned long color, char *text, int characterLimit,
        float scale, unsigned long texture, char *metrics);
extern float text_calc_fit_scale(char *text, int length, int maxWidth, float minScale);

/* label_draw_pal, the PAL copy of label_draw: the same C, with the text first shrunk to
   fit its maximum width by text_calc_fit_scale and moved by what the scale gave up. */
/* Draws a text label left, centre or right aligned, shrinking the text to fit its maximum width
 * (PAL version). */
void label_draw_pal(UiLabel *label)
{
    float y_offset = 0.0f;
    float drawX;
    float y;
    int textWidth;
    unsigned long texture;
    int fontId;
    char *position;
    char *depthPos;

    if (label->fits != 0) {
        *label->base.scale = text_calc_fit_scale(label->text, -1, label->max_width, label->full_scale);
        y_offset = 3.0f - (*label->base.scale - label->full_scale) * 10.0f;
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
    position = (char *)label->base.position;
    depthPos = (char *)label->base.scale;
    fontId = *(int *)label->base.colors;
    y = *(float *)(position + 4) + y_offset;
    texture = GetEffectTextureDescriptor(label->style);
    FontPrintScaled_pal(drawX, y, fontId, label->text, textWidth, *(float *)depthPos, texture,
            label->font);
}
