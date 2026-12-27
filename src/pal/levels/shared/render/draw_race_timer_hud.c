#include "common.h"
#include "enums/text_id_pal.h"
#include "hud_scale.h"
#include "game/text.h"
#include "game/render.h"
/* draw_race_timer_hud_pal (PAL, levels 04 and 11): the timer box, the PAL copy of v2.00's
   DrawRaceTimerHud_us2 (src/us2/levels/shared/vehicles/draw_race_timer_hud.c). It formats the elapsed time from
   the 50 Hz frame counter (hours / 180000, minutes / 3000, seconds / 50, tenths / 5), then draws the
   box (corners through hud_scale_y_with) and the centred text, whose y goes through hud_label_y_with. For language
   byte 4 the box is larger (124 by 154, 35-pixel margins, text at 130); otherwise it is v2.00's
   (112 by 142, 50-pixel margins, text at 118). Each arm keeps its own constants.

   The language byte is read as g_language_settings[4], as in the PAL menu panels: an element at an offset is
   a two-word load, which keeps it out of the delay slot of the format branch's jump, as retail. */

extern int g_current_lap __attribute__((sda));
extern int sprintf(char *, const char *, ...);
extern void hud_draw_box_frame_pal(float, float, float, float, int, int);
extern int D_L04_001B0920_gp __asm__("D_L04_001B0920__gp") __attribute__((section(".sdata")));
extern char g_str_race_time_label_format[];
extern char g_str_race_time_label_format_alt[];
extern float g_hud_scale_l04 __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern unsigned char g_language_settings[] __attribute__((sda)); /* the language byte is [4] */

extern int g_race_hud_mode __attribute__((sda));
HUD_SCALE_Y_WITH(g_race_hud_mode)

HUD_LABEL_Y_WITH(g_race_hud_mode)

/* Draws the race timer box with the elapsed time from the 50 Hz frame counter (PAL). */
void draw_race_timer_hud_pal(void) {
    float hud_scale;
    int x1, y1, x4;
    float top_f, bottom_f;
    char text[64], prefix[64];
    sprintf(prefix, GetLocalizedString(TEXT_LAP_COMPLETED), g_current_lap);
    if (D_L04_001B0920_gp / 50 % 60 < 10)
        sprintf(text, g_str_race_time_label_format, prefix, GetLocalizedString(TEXT_TIME), D_L04_001B0920_gp / 180000, D_L04_001B0920_gp / 3000 % 60, D_L04_001B0920_gp / 50 % 60, D_L04_001B0920_gp / 5 % 10);
    else
        sprintf(text, g_str_race_time_label_format_alt, prefix, GetLocalizedString(TEXT_TIME), D_L04_001B0920_gp / 180000, D_L04_001B0920_gp / 3000 % 60, D_L04_001B0920_gp / 50 % 60, D_L04_001B0920_gp / 5 % 10);
    if (g_language_settings[4] == 4) {
        float top_base = 124.0f;
        float half = 0.5f;
        float bottom_base;

        hud_scale = g_hud_scale_l04;
        x1 = hud_scale_y_with(top_base, hud_scale, half, 1);
        bottom_base = 154.0f;
        y1 = hud_scale_y_with(bottom_base, hud_scale, half, 1);
        gfx_draw_rounded_box(x1, y1, 35, g_screen_width - 35, 96, 0x60442D00);
        hud_scale = g_hud_scale_l04;
        top_f = (float)hud_scale_y_with(top_base, hud_scale, half, 1);
        bottom_f = (float)hud_scale_y_with(bottom_base, hud_scale, half, 1);
        hud_draw_box_frame_pal(top_f, bottom_f, 35.0f, (float)(g_screen_width - 35), 96, 0x55F0C070);
        x4 = g_screen_width / 2;
        text_draw_centered_large(x4, hud_label_y_with((void *)x4, 130.0f, g_hud_scale_l04, half, 1), 0x80F0F0F0ULL, text, strlen(text));
    } else {
        float top_base = 112.0f;
        float half = 0.5f;
        float bottom_base;

        hud_scale = g_hud_scale_l04;
        x1 = hud_scale_y_with(top_base, hud_scale, half, 1);
        bottom_base = 142.0f;
        y1 = hud_scale_y_with(bottom_base, hud_scale, half, 1);
        gfx_draw_rounded_box(x1, y1, 50, g_screen_width - 50, 96, 0x60442D00);
        hud_scale = g_hud_scale_l04;
        top_f = (float)hud_scale_y_with(top_base, hud_scale, half, 1);
        bottom_f = (float)hud_scale_y_with(bottom_base, hud_scale, half, 1);
        hud_draw_box_frame_pal(top_f, bottom_f, 50.0f, (float)(g_screen_width - 50), 96, 0x55F0C070);
        x4 = g_screen_width / 2;
        text_draw_centered_large(x4, hud_label_y_with((void *)x4, 118.0f, g_hud_scale_l04, half, 1), 0x80F0F0F0ULL, text, strlen(text));
    }

}
