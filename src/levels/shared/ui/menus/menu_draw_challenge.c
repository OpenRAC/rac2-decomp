#include "common.h"
#include "structs/ui.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/text.h"
#include "game/render.h"

extern UiState *g_ui_l02;
extern float g_hud_scale_l02;
extern int g_hud_mode_l02;

/* Returns scale * value + half truncated to an integer. The test on the HUD mode does not change
   the result. */
static __inline__ int menu_coord(float scale, float value, float half, int active)
{
    float scaled = scale * value + half;
    int result = scaled;

    if (result != 0 && g_hud_mode_l02 == active)
        scaled = 1.0f;
    return result;
}

/* Returns scale * value + half truncated to an integer. The final test does not change the
   result. */
static __inline__ int menu_coord2(float scale, float value, float half)
{
    float scaled = scale * value + half;
    int result = scaled;

    if (result != 0 && scaled != 0.0f)
        scaled = 1.0f;
    return result;
}

/* Returns value * scale + half truncated to an integer, used as a label's y coordinate. The
   tests on the mode and handle do not change the result. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l02;
    float scaled = value * scale + half;
    int result = scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}

/* Draws the challenge menu: the four button icons and the help text at the bottom. The text depends on the controller's state. */
void menu_draw_challenge(Moby *moby) {
    char *text;
    int state;
    char *icon;
    int y, active_mode, node_offset;
    float one, zero, rounding, base_y, icon_y;

    node_offset = 0x8710;
    base_y = 203.0f;
    rounding = 0.5f;
    active_mode = 1;
    icon = image_table_find((char *)((u8 *)g_ui_l02 + node_offset), 0x70);
    y = menu_coord(g_hud_scale_l02, base_y, rounding, active_mode);
    one = 1.0f;
    zero = 0.0f;
    icon_y = (float)y;
    gfx_draw_scaled_object_two_axes(icon, 0x60442D00, 258.0f, icon_y, one, one, zero);
    gfx_draw_scaled_object_two_axes(image_table_find((char *)((u8 *)g_ui_l02 + node_offset), 0x6F), 0x60442D00, 258.0f,
                  (float)menu_coord(g_hud_scale_l02, base_y, rounding, active_mode), one, one, zero);
    gfx_draw_scaled_object_two_axes(image_table_find((char *)((u8 *)g_ui_l02 + node_offset), 0x71), 0x55F0C070, 258.0f,
                  (float)menu_coord(g_hud_scale_l02, base_y, rounding, active_mode), one, one, zero);
    icon = image_table_find((char *)((u8 *)g_ui_l02 + node_offset), 0x72);
    y = menu_coord(g_hud_scale_l02, base_y, rounding, active_mode);
    icon_y = one;
    gfx_draw_scaled_object_two_axes(icon, 0x55F0C070, 258.0f, (float)y, icon_y, icon_y, zero);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    state = moby->state;
    if (state == 7) {
        text = GetLocalizedString(0x2F5C);
        text_draw_centered_large(254, menu_coord2(g_hud_scale_l02, 23.0f, rounding), 0x88FFFFFF, text, -1);
    } else if (state != 8 && state != 5) {
        text = GetLocalizedString(0x2F5B);
        text_draw_centered_large(262, menu_coord2(g_hud_scale_l02, 23.0f, rounding), 0x88FFFFFF, text, -1);
    }
    text = GetLocalizedString(0x2F5A);
    text_draw_centered_large(254, label_y(text, 373.0f, g_hud_scale_l02, 0.5f, 1), 0x88FFFFFF, text, -1);
}
