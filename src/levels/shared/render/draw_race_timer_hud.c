#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "game/text.h"
#include "game/render.h"
/* DrawRaceTimerHud (levels 04 and 11): the timer box. It formats the elapsed time, draws the box
   (corners through hud_scale_y_with) and the centred text, whose y goes through hud_label_y_with. */

extern int g_current_lap __attribute__((sda));
extern int sprintf(char *, const char *, ...);
extern void hud_draw_box_frame(float, float, float, float, int, int);
extern int D_L04_001B0920_gp __asm__("D_L04_001B0920__gp") __attribute__((section(".sdata")));
extern char g_str_race_time_label_format[];
extern char g_str_race_time_label_format_alt[];
extern float g_hud_scale_l04 __attribute__((sda));
extern int g_screen_width __attribute__((sda));

extern int g_race_hud_mode __attribute__((sda));
HUD_SCALE_Y_WITH(g_race_hud_mode)

HUD_LABEL_Y_WITH(g_race_hud_mode)

/* Draws the race timer box with the elapsed time as text. */
void DrawRaceTimerHud(void) {
    float hud_scale, half, top_base, bottom_base;
    int top, bottom, center_x, text_y;
    float top_f, bottom_f;
    char text[64], lap_label[64];
    sprintf(lap_label, GetLocalizedString(TEXT_LAP_COMPLETED), g_current_lap);
    if (D_L04_001B0920_gp / 60 % 60 < 10)
        sprintf(text, g_str_race_time_label_format, lap_label, GetLocalizedString(TEXT_TIME), D_L04_001B0920_gp / 216000, D_L04_001B0920_gp / 3600 % 60, D_L04_001B0920_gp / 60 % 60, D_L04_001B0920_gp / 6 % 10);
    else
        sprintf(text, g_str_race_time_label_format_alt, lap_label, GetLocalizedString(TEXT_TIME), D_L04_001B0920_gp / 216000, D_L04_001B0920_gp / 3600 % 60, D_L04_001B0920_gp / 60 % 60, D_L04_001B0920_gp / 6 % 10);
    half = 0.5f;
    top_base = 112.0f;
    hud_scale = g_hud_scale_l04;
    top = hud_scale_y_with(top_base, hud_scale, half, 1);
    bottom_base = 142.0f;
    bottom = hud_scale_y_with(bottom_base, hud_scale, half, 1);
    gfx_draw_rounded_box(top, bottom, 50, g_screen_width - 50, 96, 0x60442D00);
    hud_scale = g_hud_scale_l04;
    top_f = (float)hud_scale_y_with(top_base, hud_scale, half, 1);
    bottom_f = (float)hud_scale_y_with(bottom_base, hud_scale, half, 1);
    hud_draw_box_frame(top_f, bottom_f, 50.0f, (float)(g_screen_width - 50), 96, 0x55F0C070);
    center_x = g_screen_width / 2;
    text_y = hud_label_y_with((void *)center_x, 118.0f, g_hud_scale_l04, half, 1);
    text_draw_centered_large(center_x, text_y, 0x80F0F0F0ULL, text, strlen(text));
}
