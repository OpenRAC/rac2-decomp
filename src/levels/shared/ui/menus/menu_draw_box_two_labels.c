#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "game/text.h"
#include "game/render.h"
/* menu_draw_box_two_labels (levels 04 and 11): the menu box with its two labels. The box corners go
   through hud_scale_y_with; the two label ys go through hud_label_y_with, whose block end after each conversion
   gives retail's registers for x4 and y4. */

extern float g_hud_scale_l04 __attribute__((sda));
extern int g_race_hud_mode __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern void hud_draw_box_frame(float, float, float, float, int, int);

HUD_SCALE_Y_WITH(g_race_hud_mode)

HUD_LABEL_Y_WITH(g_race_hud_mode)

/* Draws a menu box with two text labels on it. */
void menu_draw_box_two_labels(void) {
    char window[32];
    float hud_scale, half, bottom_base, top_base;
    int top, bottom, window_top, window_bottom, center_x, title_y, active_mode;

    half = 0.5f;
    active_mode = 1;
    top_base = 263.0f;
    hud_scale = g_hud_scale_l04;
    top = hud_scale_y_with(top_base, hud_scale, half, active_mode);
    bottom_base = 371.0f;
    bottom = hud_scale_y_with(bottom_base, hud_scale, half, active_mode);
    gfx_draw_rounded_box(top, bottom, 130, 384, 96, 0x60442D00);
    hud_scale = g_hud_scale_l04;
    hud_draw_box_frame((float)hud_scale_y_with(top_base, hud_scale, half, active_mode), (float)hud_scale_y_with(bottom_base, hud_scale, half, active_mode),
                  130.0f, 384.0f, 96, 0x55F0C070);
    hud_scale = g_hud_scale_l04;
    window_top = hud_scale_y_with(222.0f, hud_scale, half, active_mode);
    window_bottom = hud_label_y_with((void *)window_top, 479.0f, hud_scale, half, 1);
    FontSetWindow(window, window_top, window_bottom, 44, 468, 256, 299, 16, 3);
    text_draw_window_medium(window, (int)0x80F0F0F0, GetLocalizedString(TEXT_HOVERBIKE_CONTROLS), -1);
    center_x = g_screen_width / 2;
    title_y = hud_label_y_with((void *)center_x, 349.0f, g_hud_scale_l04, half, 1);
    text_draw_centered_medium(center_x, title_y, (int)0x80F0F0F0, GetLocalizedString(TEXT_PRESS_THE_BUTTON_TO_START), -1);
}
