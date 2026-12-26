#include "common.h"
#include "structs/ui_pal.h"

/* text_panel_update_fade_pal, the PAL copy of text_panel_update_fade: the same C, where the fade steps by 9, a loop
   drops to a smaller text mode until the widest line fits, and the margins follow the mode. */
extern int *ref_L00_00338810_00(void *);

extern void ref_L00_00338810_01(void *, float);

extern float g_text_panel_edge_scale_override __attribute__((sda));

extern float g_text_panel_corner_scale_override __attribute__((sda));

extern int text_measure_width_small_scaled(char *, int, float);

extern float text_panel_mode_scale_pal(void *, int);

/* Fades the text panel in or out and fits its text: steps the alpha by 9, drops to a smaller text
 * mode until the widest line fits, and sets the panel size and border scales (PAL version). */
void text_panel_update_fade_pal(UiTextBox *object)
{
    UiTextBox *panel = object;
    u32 *color_box;
    u32 *color_text;
    u32 *color_top;
    u32 *color_side;
    int counter = panel->timer;
    int alpha = *(u8 *)((u8 *)(u32 *)panel->box_color + 3);
    int alpha_shifted;
    int half_height;
    int half_width;
    int i;
    float height_float;
    float height_scale;
    float zero;

    if (counter > 0) {
        alpha += 9;
        counter--;
        alpha = (alpha < 0x61) ? alpha : 0x60;
        panel->timer = counter;
    } else {
        alpha = (alpha - 9 >= 0) ? alpha - 9 : 0;
    }

    if (alpha == 0) {
        *(int *)*(int *)&panel->fade = 0;
        return;
    }

    alpha_shifted = alpha << 24;

    color_box = (u32 *)panel->box_color;
    *color_box = (*color_box & 0x00FFFFFF) | (u32)alpha_shifted;
    color_text = (u32 *)panel->text_color;
    *color_text = (*color_text & 0x00FFFFFF) | (u32)alpha_shifted;
    color_top = (u32 *)ref_L00_00338810_00(&panel->corner);
    *color_top = (*color_top & 0x00FFFFFF) | (u32)alpha_shifted;
    color_side = (u32 *)ref_L00_00338810_00(&panel->edge);
    *color_side = (*color_side & 0x00FFFFFF) | (u32)alpha_shifted;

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
    zero = 0.0f;
    ref_L00_00338810_01(&panel->edge, ((float)half_width - 4.0000000000000000000000e+01f)
            * 0.004950495f * 5.6749999523162841796875e-01f
            + 4.9999998882412910461426e-03f);
    if (zero < g_text_panel_edge_scale_override)
        ref_L00_00338810_01(&panel->edge, g_text_panel_edge_scale_override);
    half_height = panel->half_height;
    height_float = (float)half_height;
    height_scale = (height_float - 1.4000000000000000000000e+01f) * 6.5789474174380302429199e-03f;
    ref_L00_00338810_01(&panel->corner, height_scale * 8.5000002384185791015625e-01f
            + 2.9999999329447746276855e-02f);
    if (zero <= g_text_panel_corner_scale_override)
        ref_L00_00338810_01(&panel->corner, g_text_panel_corner_scale_override);
    panel->height = height_scale * 3.0600000000000000000000e+02f
            + 2.3500000000000000000000e+01f;
}
