#include "common.h"
#include "structs/ui.h"

/* Bordered text panel: background box, six border pieces, then the text lines.
   The border offsets are per-program records (ref_ names); 0x1D0 is a float field. */
typedef struct { float x, y; } BorderOffset;
typedef struct { int x, y; } TextOffset;
typedef struct { TextOffset a, b, c; } TextOffsets;
extern BorderOffset g_text_panel_corner_offset;
extern BorderOffset g_text_panel_edge_offset;
extern TextOffsets g_text_panel_text_offsets;
extern void gfx_draw_screen_rectangle(int, int, int, int, int, void *);
extern void widget_set_position(void *, float, float, float, float);
extern void widget_set_scale(void *, float, float, float, float);
extern void sprite_draw(void *);
extern void text_draw_small(int, int, long, signed char *, int);

/* Draws a text panel with a coloured background, border pieces on each side and its lines of text. */
void text_panel_draw(UiTextBox *panel)
{
    unsigned int colors[4];
    BorderOffset corner;
    BorderOffset edge;
    TextOffsets text;
    float centerX, centerY;
    int i = 0, textX, textY;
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
    widget_set_position(cornerPiece, ((panel->position)[0] - (float)panel->half_width) - corner.x,
                      ((panel->position)[1] - (float)panel->half_height) - corner.y, 0.0f, 0.0f);
    widget_set_scale(cornerPiece, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(cornerPiece);
    widget_set_position(cornerPiece, (panel->position)[0] + (float)panel->half_width + corner.x + 1.0f,
                      ((panel->position)[1] - (float)panel->half_height) - corner.y, 0.0f, 0.0f);
    widget_set_scale(cornerPiece, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(cornerPiece);
    widget_set_position(edgePiece, (panel->position)[0] + (float)panel->half_width + edge.x,
                       ((panel->position)[1] - (float)panel->half_height) - edge.y, 0.0f, 0.0f);
    widget_set_scale(edgePiece, 1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    widget_set_position(edgePiece, ((panel->position)[0] - (float)panel->half_width) - edge.x + 1.0f,
                       ((panel->position)[1] - (float)panel->half_height) - edge.y, 0.0f, 0.0f);
    widget_set_scale(edgePiece, -1.0f, 1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    widget_set_position(edgePiece, (panel->position)[0] + (float)panel->half_width + edge.x,
                       (((panel->position)[1] - (float)panel->half_height) - edge.y) + panel->height, 0.0f, 0.0f);
    widget_set_scale(edgePiece, 1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    widget_set_position(edgePiece, (((panel->position)[0] - (float)panel->half_width) - edge.x) + 1.0f,
                       (((panel->position)[1] - (float)panel->half_height) - edge.y) + panel->height, 0.0f, 0.0f);
    widget_set_scale(edgePiece, -1.0f, -1.0f, 0.0f, 0.0f);
    sprite_draw(edgePiece);
    centerX = (panel->position)[0];
    centerY = (panel->position)[1];
    text = g_text_panel_text_offsets;
    textX = (int)((centerX - (float)panel->half_width) + (float)panel->text_x);
    textY = (int)(centerY - (float)panel->half_height);
    if (panel->kind == 1 && (int)panel->lines[0]) {
        for (; i < panel->line_count; i++)
            text_draw_small(textX + text.b.x, textY + text.b.y + i * 16,
                         *(unsigned int *)panel->text_color, panel->lines[i], -1);
    }
}
