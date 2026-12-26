#include "common.h"
#include "structs/ui.h"

/* The fade alpha of a mesh: the alpha byte of its colours, and the two
   sub-objects' fade values.  Both callees and both fade limits sit at a
   different address in every program that holds this function, so they are
   named after the function that uses them. */
extern int *ref_L00_00338810_00(void *);

extern void ref_L00_00338810_01(void *, float);

extern float g_text_panel_edge_scale_override __attribute__((sda));

extern float g_text_panel_corner_scale_override __attribute__((sda));

/* Fades a text panel in while it should show and out when it should not, and sizes its border pieces to fit the text. */
void text_panel_update_fade(UiTextBox *object)
{
    UiTextBox *panel = object;
    u32 *fill_color;
    u32 *text_color;
    u32 *bracket_color;
    u32 *top_color;
    int show_timer = panel->timer;
    int alpha = *(u8 *)((u8 *)(u32 *)panel->box_color + 3);
    int line_count;
    int base_size;
    float height_float;
    float tween;
    float zero;

    if (show_timer > 0) {
        alpha += 8;
        show_timer--;
        alpha = (alpha < 0x61) ? alpha : 0x60;
        panel->timer = show_timer;
    } else {
        alpha = (alpha - 8 >= 0) ? alpha - 8 : 0;
    }

    if (alpha == 0) {
        *(int *)panel->fade = 0;
        return;
    }

    tween = 0.0f;
    alpha <<= 24;

    fill_color = (u32 *)panel->box_color;
    *fill_color = (*fill_color & 0x00FFFFFF) | (u32)alpha;
    text_color = (u32 *)panel->text_color;
    *text_color = (*text_color & 0x00FFFFFF) | (u32)alpha;
    bracket_color = (u32 *)ref_L00_00338810_00(&panel->corner);
    *bracket_color = (*bracket_color & 0x00FFFFFF) | (u32)alpha;
    top_color = (u32 *)ref_L00_00338810_00(&panel->edge);
    *top_color = (*top_color & 0x00FFFFFF) | (u32)alpha;

    if (panel->kind != 1)
        return;

    base_size = panel->max_width;
    line_count = panel->line_count;
    panel->text_x = 8;
    panel->text_y = 6;
    panel->half_height = ((line_count << 4) >> 1) + 6;
    panel->half_width = (base_size >> 1) + 8;
    zero = tween;
    ref_L00_00338810_01(&panel->edge, ((float)((base_size >> 1) + 8) - 40.0f)
            * 0.004950495f * 0.5675f
            + 0.005f);
    if (zero < g_text_panel_edge_scale_override)
        ref_L00_00338810_01(&panel->edge, g_text_panel_edge_scale_override);
    line_count = panel->half_height;
    height_float = (float)line_count;
    tween = (height_float - 14.0f) * 0.0065789474f;
    ref_L00_00338810_01(&panel->corner, tween * 0.85f
            + 0.03f);
    if (zero <= g_text_panel_corner_scale_override)
        ref_L00_00338810_01(&panel->corner, g_text_panel_corner_scale_override);
    panel->height = tween * 306.0f
            + 23.5f;
}
