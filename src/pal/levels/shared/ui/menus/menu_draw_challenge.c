#include "common.h"
#include "structs/ui_pal.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/text.h"
#include "game/render.h"

/* menu_draw_challenge_pal (PAL, levels 2, 3, 4, 9, 12, 17, 20 and 30): the PAL copy of
   menu_draw_challenge, from v2.00's menu_draw_challenge_us2 menu_draw_challenge.c. It uses PAL's
   text ids. Both header labels are drawn at x 254 with text_draw_centered_small and move up one pixel when
   the display mode is 1; in that mode the bottom label moves down two pixels. */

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

static __inline__ int footer_y(float value, float scale, float half, int active)
{
    float scaled = half + scale * value;

    if (g_hud_mode_l02 == active)
        return (int)(scaled + 2.0f);
    return (int)scaled;
}

void menu_draw_challenge_pal(Moby *moby) {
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
        text = GetLocalizedString(0xE81);
        text_draw_centered_small(254, header_y(23.0f, g_hud_scale_l02, rounding, active_mode), 0x88FFFFFF, text, -1);
    } else if (state != 8 && state != 5) {
        text = GetLocalizedString(0xE80);
        text_draw_centered_small(254, header_y(23.0f, g_hud_scale_l02, rounding, active_mode), 0x88FFFFFF, text, -1);
    }
    text = GetLocalizedString(0xE7F);
    text_draw_centered_large(254, footer_y(373.0f, g_hud_scale_l02, 0.5f, 1), 0x88FFFFFF, text, -1);
}
