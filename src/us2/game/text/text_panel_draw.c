#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_00339B00, the USA v2.00 copy of func_00338AD8: the same bordered panel, where the
   text offset comes from a table indexed by the panel's mode (0x1C4), and the text is drawn
   with the float wrapper at the scale func_US2_003396E8 gives that mode.
   Retail builds the table's base through $gp and the address of its y field through lui/addiu,
   so the one table has two names: the SDATA view for x, the absolute name for y. */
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
extern void text_draw_small_scaled_us2(float, float, u64, u8 *, int, float);
extern float text_panel_get_scale_us2(void *, int);

void text_panel_draw_us2(UiTextBox *object)
{
    unsigned int colours[4];
    BorderOffset corner_offset;
    BorderOffset edge_offset;
    float x, y;
    int i = 0, text_x, text_y;
    UiSprite *corner_widget = &object->corner;
    UiSprite *edge_widget = &object->edge;
    colours[0] = *(unsigned int *)object->box_color;
    colours[1] = colours[0];
    colours[2] = colours[0];
    colours[3] = colours[0];
    gfx_draw_screen_rectangle((int)((object->position)[0] - (float)object->half_width),
                 (int)((object->position)[1] - (float)object->half_height),
                 (int)((object->position)[0] + (float)object->half_width),
                 (int)((object->position)[1] + (float)object->half_height), 0xfffff0, colours);
    corner_offset = g_text_panel_corner_offset;
    edge_offset = g_text_panel_edge_offset;
    widget_set_position(corner_widget, ((object->position)[0] - (float)object->half_width) - corner_offset.x,
                      ((object->position)[1] - (float)object->half_height) - corner_offset.y, 0.0f, 0.0f);
    widget_set_scale(corner_widget, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(corner_widget);
    widget_set_position(corner_widget, (object->position)[0] + (float)object->half_width + corner_offset.x + 1.0f,
                      ((object->position)[1] - (float)object->half_height) - corner_offset.y, 0.0f, 0.0f);
    widget_set_scale(corner_widget, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(corner_widget);
    widget_set_position(edge_widget, (object->position)[0] + (float)object->half_width + edge_offset.x,
                       ((object->position)[1] - (float)object->half_height) - edge_offset.y, 0.0f, 0.0f);
    widget_set_scale(edge_widget, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(edge_widget);
    widget_set_position(edge_widget, ((object->position)[0] - (float)object->half_width) - edge_offset.x + 1.0f,
                       ((object->position)[1] - (float)object->half_height) - edge_offset.y, 0.0f, 0.0f);
    widget_set_scale(edge_widget, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(edge_widget);
    widget_set_position(edge_widget, (object->position)[0] + (float)object->half_width + edge_offset.x,
                       (((object->position)[1] - (float)object->half_height) - edge_offset.y) + object->height, 0.0f, 0.0f);
    widget_set_scale(edge_widget, 1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(edge_widget);
    widget_set_position(edge_widget, (((object->position)[0] - (float)object->half_width) - edge_offset.x) + 1.0f,
                       (((object->position)[1] - (float)object->half_height) - edge_offset.y) + object->height, 0.0f, 0.0f);
    widget_set_scale(edge_widget, -1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(edge_widget);
    x = (object->position)[0];
    y = (object->position)[1];
    text_x = (int)((x - (float)object->half_width) + (float)object->text_x);
    text_y = (int)(y - (float)object->half_height);
    if ((int)object->lines[0]) {
        for (; i < object->line_count; i++) {
            int text_mode = object->kind;
            text_draw_small_scaled_us2((float)(text_x + ref_00338AD8_02_gp[text_mode].x),
                              (float)(text_y + g_text_panel_text_offsets[text_mode].y + i * 16),
                              *(unsigned int *)object->text_color, object->lines[i], -1,
                              text_panel_get_scale_us2(object, text_mode));
        }
    }
}
