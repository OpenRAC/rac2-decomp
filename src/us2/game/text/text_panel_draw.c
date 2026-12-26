#include "include_asm.h"
#include "common.h"
#include "structs/ui_us2.h"

/* func_PAL_0033A9B0, the PAL copy of func_00338AD8: the same panel, where the text lines are drawn
   in every mode (USA only in mode 1), at the offsets of the panel's mode, with the scaled text call
   and the scale of text_panel_get_scale_us2.
   Bordered text panel: background box, six border pieces, then the text lines.
   The border offsets are per-program records (ref_ names); 0x1D0 is a float field.
   Retail reaches the offset table's x column through $gp and its y column as an absolute address,
   so the table has two names, as in other mixed GP/absolute accesses (docs/build/compiler-notes.md). */
typedef struct { float x, y; } BorderOffset;
typedef struct { int x, y; } TextOffset;
extern BorderOffset g_text_panel_corner_offset;
extern BorderOffset g_text_panel_edge_offset;
extern TextOffset g_text_panel_text_offsets[] __attribute__((sda));
extern TextOffset ref_00338AD8_02_gp[] SDATA(ref_00338AD8_02);
extern void gfx_draw_screen_rectangle(int, int, int, int, int, void *);
extern void widget_set_position(void *, float, float, float, float);
extern void widget_set_scale(void *, float, float, float, float);
extern void sprite_draw(void *);
extern float text_panel_get_scale_us2(void *, int);
extern void text_draw_small_scaled_us2(float, float, long, signed char *, int, float);

/* Draws the bordered text panel: background box, border pieces, then the text lines (PAL version). */
void text_panel_draw_us2(UiTextBox *object)
{
    unsigned int colors[4];
    BorderOffset corner;
    BorderOffset edge;
    float x, y;
    int i = 0, text_x, text_y;
    UiSprite *top = &object->corner;
    UiSprite *side = &object->edge;
    colors[0] = *(unsigned int *)object->box_color;
    colors[1] = colors[0];
    colors[2] = colors[0];
    colors[3] = colors[0];
    gfx_draw_screen_rectangle((int)((object->position)[0] - (float)object->half_width),
                 (int)((object->position)[1] - (float)object->half_height),
                 (int)((object->position)[0] + (float)object->half_width),
                 (int)((object->position)[1] + (float)object->half_height), 0xfffff0, colors);
    corner = g_text_panel_corner_offset;
    edge = g_text_panel_edge_offset;
    widget_set_position(top, ((object->position)[0] - (float)object->half_width) - corner.x,
                      ((object->position)[1] - (float)object->half_height) - corner.y, 0.0f, 0.0f);
    widget_set_scale(top, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(top);
    widget_set_position(top, (object->position)[0] + (float)object->half_width + corner.x + 1.0f,
                      ((object->position)[1] - (float)object->half_height) - corner.y, 0.0f, 0.0f);
    widget_set_scale(top, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(top);
    widget_set_position(side, (object->position)[0] + (float)object->half_width + edge.x,
                       ((object->position)[1] - (float)object->half_height) - edge.y, 0.0f, 0.0f);
    widget_set_scale(side, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(side);
    widget_set_position(side, ((object->position)[0] - (float)object->half_width) - edge.x + 1.0f,
                       ((object->position)[1] - (float)object->half_height) - edge.y, 0.0f, 0.0f);
    widget_set_scale(side, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(side);
    widget_set_position(side, (object->position)[0] + (float)object->half_width + edge.x,
                       (((object->position)[1] - (float)object->half_height) - edge.y) + object->height, 0.0f, 0.0f);
    widget_set_scale(side, 1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(side);
    widget_set_position(side, (((object->position)[0] - (float)object->half_width) - edge.x) + 1.0f,
                       (((object->position)[1] - (float)object->half_height) - edge.y) + object->height, 0.0f, 0.0f);
    widget_set_scale(side, -1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(side);
    x = (object->position)[0];
    y = (object->position)[1];
    text_x = (int)((x - (float)object->half_width) + (float)object->text_x);
    text_y = (int)(y - (float)object->half_height);
    if ((int)object->lines[0]) {
        for (; i < object->line_count; i++) {
            int mode = object->kind;
            text_draw_small_scaled_us2((float)(text_x + ref_00338AD8_02_gp[mode].x),
                              (float)(text_y + g_text_panel_text_offsets[mode].y + i * 16),
                              *(unsigned int *)object->text_color, object->lines[i], -1,
                              text_panel_get_scale_us2(object, mode));
        }
    }
}
