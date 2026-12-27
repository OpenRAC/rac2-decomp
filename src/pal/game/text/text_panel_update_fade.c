#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/particles.h"

/* text_panel_update_fade_pal, the PAL copy of text_panel_update_fade: the same C, where the fade steps by 9, a loop
   drops to a smaller text mode until the widest line fits, and the margins follow the mode. */

extern float g_text_panel_edge_scale_override __attribute__((sda));

extern float g_text_panel_corner_scale_override __attribute__((sda));

extern int text_measure_width_small_scaled(char *, int, float);

extern float text_panel_mode_scale_pal(void *, int);

/* Fades the text panel in or out and fits its text: steps the alpha by 9, drops to a smaller text
 * mode until the widest line fits, and sets the panel size and border scales (PAL version). */
void text_panel_update_fade_pal(UiTextBox *object)
{
    UiTextBox *panel = object;
    u32 *fill_color;
    u32 *color_text;
    u32 *bracket_color;
    u32 *top_color;
    int show_timer = panel->timer;
    int alpha = *(u8 *)((u8 *)(u32 *)panel->box_color + 3);
    int alpha_shifted;
    int half_height;
    int half_width;
    int i;
    float height_float;
    float height_scale;

    if (show_timer > 0) {
        alpha += 9;
        show_timer--;
        alpha = (alpha < 0x61) ? alpha : 0x60;
        panel->timer = show_timer;
    } else {
        alpha = (alpha - 9 >= 0) ? alpha - 9 : 0;
    }

    if (alpha == 0) {
        *(int *)panel->fade = 0;
        return;
    }

    alpha_shifted = alpha << 24;

    fill_color = (u32 *)panel->box_color;
    *fill_color = (*fill_color & 0x00FFFFFF) | (u32)alpha_shifted;
    color_text = (u32 *)panel->text_color;
    *color_text = (*color_text & 0x00FFFFFF) | (u32)alpha_shifted;
    bracket_color = (u32 *)widget_get_colors(&panel->corner);
    *bracket_color = (*bracket_color & 0x00FFFFFF) | (u32)alpha_shifted;
    top_color = (u32 *)widget_get_colors(&panel->edge);
    *top_color = (*top_color & 0x00FFFFFF) | (u32)alpha_shifted;

    while (panel->max_width > 0x1D5 && panel->kind != 0) {
        panel->kind -= 1;
        if ((int)panel->lines[0] != 0) {
            panel->max_width = 0;
            for (i = 0; i < panel->line_count; i++) {
                float scale = text_panel_mode_scale_pal(panel, panel->kind);
                int line_width = text_measure_width_small_scaled(panel->lines[i], -1, scale);
                panel->max_width = (panel->max_width < line_width) ? line_width : panel->max_width;
            }
        }
    }

    switch (panel->kind) {
    case 0:
        panel->text_x = 5;
        panel->text_y = 5;
        break;
    case 1:
        panel->text_x = 6;
        panel->text_y = 5;
        break;
    case 2:
        panel->text_x = 8;
        panel->text_y = 6;
        break;
    }

    if (panel->kind == 3)
        return;

    half_width = (panel->max_width >> 1) + panel->text_x;
    half_height = ((panel->line_count << 4) >> 1) + panel->text_y;
    panel->half_width = half_width;
    panel->half_height = half_height;
    sprite_set_frame(&panel->edge, ((float)half_width - 40.0f)
            * 0.004950495f * 0.5675f
            + 0.005f);
    if (0.0f < g_text_panel_edge_scale_override)
        sprite_set_frame(&panel->edge, g_text_panel_edge_scale_override);
    half_height = panel->half_height;
    height_float = (float)half_height;
    height_scale = (height_float - 14.0f) * 0.0065789474f;
    sprite_set_frame(&panel->corner, height_scale * 0.85f
            + 0.03f);
    if (0.0f <= g_text_panel_corner_scale_override)
        sprite_set_frame(&panel->corner, g_text_panel_corner_scale_override);
    panel->height = height_scale * 306.0f
            + 23.5f;
}
