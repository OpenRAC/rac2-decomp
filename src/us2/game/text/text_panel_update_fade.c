#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_00339740, the USA v2.00 copy of func_00338810: the same fade, with a
   new step before the layout: while the widest row is 470 or more, take the
   next smaller scale from func_US2_003396E8 and measure the rows again. */
extern int *widget_get_colors(void *);

extern void sprite_set_frame(void *, float);

extern int text_measure_width_small_scaled(u8 *, int, float);

extern float text_panel_get_scale_us2(void *, int);

extern float g_text_panel_edge_scale_override __attribute__((sda));

extern float g_text_panel_corner_scale_override __attribute__((sda));

void text_panel_update_fade_us2(UiTextBox *object)
{
    UiTextBox *panel = object;
    u32 *fill_color;
    u32 *text_color;
    u32 *bracket_color;
    u32 *top_color;
    u32 fade;
    int fade_frames = panel->timer;
    int alpha = *(u8 *)((u8 *)(u32 *)panel->box_color + 3);
    int half_height;
    int half_width;
    int i;
    float height_f;
    float height_scale;
    float zero;

    if (fade_frames > 0) {
        alpha += 8;
        fade_frames--;
        alpha = (alpha < 0x61) ? alpha : 0x60;
        panel->timer = fade_frames;
    } else {
        alpha = (alpha - 8 >= 0) ? alpha - 8 : 0;
    }

    if (alpha == 0) {
        *(int *)*(int *)&panel->fade = 0;
        return;
    }

    fade = alpha << 24;

    fill_color = (u32 *)panel->box_color;
    *fill_color = (*fill_color & 0x00FFFFFF) | fade;
    text_color = (u32 *)panel->text_color;
    *text_color = (*text_color & 0x00FFFFFF) | fade;
    bracket_color = (u32 *)widget_get_colors(&panel->corner);
    *bracket_color = (*bracket_color & 0x00FFFFFF) | fade;
    top_color = (u32 *)widget_get_colors(&panel->edge);
    *top_color = (*top_color & 0x00FFFFFF) | fade;

    while (panel->max_width >= 0x1D6 && panel->kind != 0) {
        panel->kind = panel->kind - 1;
        if ((u8 *)panel->lines[0] != 0) {
            panel->max_width = 0;
            for (i = 0; i < panel->line_count; i++) {
                int width = text_measure_width_small_scaled(panel->lines[i], -1,
                        text_panel_get_scale_us2(panel, panel->kind));
                int widest = panel->max_width;

                if (widest < width)
                    widest = width;
                panel->max_width = widest;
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

    zero = 0.0f;
    half_width = (panel->max_width >> 1) + panel->text_x;
    half_height = ((panel->line_count << 4) >> 1) + panel->text_y;
    panel->half_width = half_width;
    panel->half_height = half_height;
    sprite_set_frame(&panel->edge, ((float)half_width - 40.0f) * 0.004950495f * 0.5675f + 0.005f);
    if (zero < g_text_panel_edge_scale_override)
        sprite_set_frame(&panel->edge, g_text_panel_edge_scale_override);
    height_f = (float)panel->half_height;
    height_scale = (height_f - 14.0f) * 0.0065789474f;
    sprite_set_frame(&panel->corner, height_scale * 0.85f + 0.03f);
    if (zero <= g_text_panel_corner_scale_override)
        sprite_set_frame(&panel->corner, g_text_panel_corner_scale_override);
    panel->height = height_scale * 306.0f + 23.5f;
}
