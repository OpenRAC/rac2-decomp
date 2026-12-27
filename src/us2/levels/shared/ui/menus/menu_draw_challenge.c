#include "common.h"
#include "structs/ui_us2.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/render.h"
#include "structs/moby.h"

/* menu_draw_challenge_us2 (USA v2.00, levels 2, 3, 4, 9, 12, 17, 20 and 30): the v2.00 copy of
   menu_draw_challenge. It uses v2.00's text ids, and its two header labels move up one pixel
   when the display mode is 1. */

extern UiState *g_ui_l02;
extern float g_hud_scale_l02;
extern int g_hud_mode_l02;

static __inline__ int menu_coord(float scale, float value, float half, int active)
{
    float scaled = scale * value + half;
    int result = scaled;

    if (result != 0 && g_hud_mode_l02 == active)
        scaled = 1.0f;
    return result;
}

static __inline__ int header_y(float value, float scale, float half, int active)
{
    float scaled = scale * value + half;

    if (g_hud_mode_l02 == active)
        return (int)(scaled + -1.0f);
    return (int)scaled;
}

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

void menu_draw_challenge_us2(Moby *moby) {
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
        text = GetLocalizedString(0x2DF2);
        text_draw_centered_large(254, header_y(23.0f, g_hud_scale_l02, rounding, active_mode), 0x88FFFFFF, text, -1);
    } else if (state != 8 && state != 5) {
        text = GetLocalizedString(0x2DF1);
        text_draw_centered_large(262, header_y(23.0f, g_hud_scale_l02, rounding, active_mode), 0x88FFFFFF, text, -1);
    }
    text = GetLocalizedString(0x2DF0);
    text_draw_centered_large(254, label_y(text, 373.0f, g_hud_scale_l02, 0.5f, 1), 0x88FFFFFF, text, -1);
}
