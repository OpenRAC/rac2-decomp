#include "common.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/moby.h"

/* text_panel_draw_pal, the PAL copy of text_panel_draw: the same panel, where the text lines are drawn
   in every mode (USA only in mode 1), at the offsets of the panel's mode, with the scaled text call
   and the scale of text_panel_get_scale_us2.
   Bordered text panel: background box, six border pieces, then the text lines.
   The border offsets are per-program records (ref_ names); 0x1D0 is a float field.
   Retail reaches the offset table's x column through $gp and its y column as an absolute address,
   so the table has two names, as in other mixed GP/absolute accesses (docs/build/compiler-notes.md). */

extern Vec2f g_text_panel_corner_offset;
extern Vec2f g_text_panel_edge_offset;
extern Vec2i g_text_panel_text_offsets[] __attribute__((sda));
extern Vec2i g_text_panel_text_offsets_gp[] SDATA(ref_00338AD8_02);
extern float text_panel_get_scale_us2(void *, int);
extern void text_draw_small_scaled_us2(float, float, long, signed char *, int, float);

/* Draws the bordered text panel: background box, border pieces, then the text lines (PAL version). */
void text_panel_draw_us2(UiTextBox *panel)
{
    unsigned int colors[4];
    Vec2f corner;
    Vec2f edge;
    float centerX, centerY;
    int i = 0, text_x, textY;
    UiSprite *cornerPiece = &panel->corner;
    UiSprite *edgePiece = &panel->edge;
    colors[0] = *(unsigned int *)panel->box_color;
    colors[1] = colors[0];
    colors[2] = colors[0];
    colors[3] = colors[0];
    gfx_draw_screen_rectangle((int)((panel->position)[0] - (float)panel->half_width),
                 (int)((panel->position)[1] - (float)panel->half_height),
                 (int)((panel->position)[0] + (float)panel->half_width),
                 (int)((panel->position)[1] + (float)panel->half_height), 0xfffff0, colors);
    corner = g_text_panel_corner_offset;
    edge = g_text_panel_edge_offset;
    widget_set_position(cornerPiece, (panel->position[0] - (float)panel->half_width) - corner.x,
                      (panel->position[1] - (float)panel->half_height) - corner.y, 0.0f, 0.0f);
    widget_set_scale(cornerPiece, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(cornerPiece);
    widget_set_position(cornerPiece, panel->position[0] + (float)panel->half_width + corner.x + 1.0f,
                      (panel->position[1] - (float)panel->half_height) - corner.y, 0.0f, 0.0f);
    widget_set_scale(cornerPiece, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(cornerPiece);
    widget_set_position(edgePiece, panel->position[0] + (float)panel->half_width + edge.x,
                       (panel->position[1] - (float)panel->half_height) - edge.y, 0.0f, 0.0f);
    widget_set_scale(edgePiece, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    widget_set_position(edgePiece, (panel->position[0] - (float)panel->half_width) - edge.x + 1.0f,
                       (panel->position[1] - (float)panel->half_height) - edge.y, 0.0f, 0.0f);
    widget_set_scale(edgePiece, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    widget_set_position(edgePiece, panel->position[0] + (float)panel->half_width + edge.x,
                       ((panel->position[1] - (float)panel->half_height) - edge.y) + panel->height, 0.0f, 0.0f);
    widget_set_scale(edgePiece, 1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    widget_set_position(edgePiece, ((panel->position[0] - (float)panel->half_width) - edge.x) + 1.0f,
                       ((panel->position[1] - (float)panel->half_height) - edge.y) + panel->height, 0.0f, 0.0f);
    widget_set_scale(edgePiece, -1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    centerX = panel->position[0];
    centerY = panel->position[1];
    text_x = (int)((centerX - (float)panel->half_width) + (float)panel->text_x);
    textY = (int)(centerY - (float)panel->half_height);
    if ((int)panel->lines[0]) {
        for (; i < panel->line_count; i++) {
            int mode = panel->kind;
            text_draw_small_scaled_us2((float)(text_x + g_text_panel_text_offsets_gp[mode].x),
                              (float)(textY + g_text_panel_text_offsets[mode].y + i * 16),
                              *(unsigned int *)panel->text_color, panel->lines[i], -1,
                              text_panel_get_scale_us2(panel, mode));
        }
    }
}
