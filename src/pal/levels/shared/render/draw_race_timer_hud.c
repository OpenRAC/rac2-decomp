#include "common.h"
#include "game/text.h"
#include "game/render.h"
/* draw_race_timer_hud_pal (PAL, levels 04 and 11): the timer box, the PAL copy of v2.00's
   race_timer_hud_draw_us2 (src/us2/levels/shared/vehicles/race_timer_hud_draw.c). It formats the elapsed time from
   the 50 Hz frame counter (hours / 180000, minutes / 3000, seconds / 50, tenths / 5), then draws the
   box (corners through menu_coord) and the centred text, whose y goes through label_y. For language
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
/* The shared HUD rounding helper; the dead mode arm leaves a scheduling boundary. */
static __inline__ int menu_coord(float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = scale * value + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* label_y, the HUD label idiom (the shared definition in src/levels/15_gorn/gorn_hud_draw_sprites.c, `active`
   the literal 1 at every call). Its tests do not change the result: flow deletes their stores and
   jump2 their jumps, but only after allocation and both scheduling passes, which see the block they
   end. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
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

/* Draws the race timer box with the elapsed time from the 50 Hz frame counter (PAL). */
void draw_race_timer_hud_pal(void) {
    float hud_scale;
    int x1, y1, x4, active;
    float top_f, bottom_f;
    char text[64], prefix[64];
    sprintf(prefix, GetLocalizedString(0xEA7), g_current_lap);
    if (D_L04_001B0920_gp / 50 % 60 < 10)
        sprintf(text, g_str_race_time_label_format, prefix, GetLocalizedString(0xEA8), D_L04_001B0920_gp / 180000, D_L04_001B0920_gp / 3000 % 60, D_L04_001B0920_gp / 50 % 60, D_L04_001B0920_gp / 5 % 10);
    else
        sprintf(text, g_str_race_time_label_format_alt, prefix, GetLocalizedString(0xEA8), D_L04_001B0920_gp / 180000, D_L04_001B0920_gp / 3000 % 60, D_L04_001B0920_gp / 50 % 60, D_L04_001B0920_gp / 5 % 10);
    active = 1;
    if (g_language_settings[4] == 4) {
        float top_base = 124.0f;
        float half = 0.5f;
        float bottom_base;

        hud_scale = g_hud_scale_l04;
        x1 = menu_coord(top_base, hud_scale, half, active);
        bottom_base = 154.0f;
        y1 = menu_coord(bottom_base, hud_scale, half, active);
        gfx_draw_rounded_box(x1, y1, 35, g_screen_width - 35, 96, 0x60442D00);
        hud_scale = g_hud_scale_l04;
        top_f = (float)menu_coord(top_base, hud_scale, half, active);
        bottom_f = (float)menu_coord(bottom_base, hud_scale, half, active);
        hud_draw_box_frame_pal(top_f, bottom_f, 35.0f, (float)(g_screen_width - 35), 96, 0x55F0C070);
        x4 = g_screen_width / 2;
        text_draw_centered_large(x4, label_y((void *)x4, 130.0f, g_hud_scale_l04, half, 1), 0x80F0F0F0ULL, text, strlen(text));
    } else {
        float top_base = 112.0f;
        float half = 0.5f;
        float bottom_base;

        hud_scale = g_hud_scale_l04;
        x1 = menu_coord(top_base, hud_scale, half, active);
        bottom_base = 142.0f;
        y1 = menu_coord(bottom_base, hud_scale, half, active);
        gfx_draw_rounded_box(x1, y1, 50, g_screen_width - 50, 96, 0x60442D00);
        hud_scale = g_hud_scale_l04;
        top_f = (float)menu_coord(top_base, hud_scale, half, active);
        bottom_f = (float)menu_coord(bottom_base, hud_scale, half, active);
        hud_draw_box_frame_pal(top_f, bottom_f, 50.0f, (float)(g_screen_width - 50), 96, 0x55F0C070);
        x4 = g_screen_width / 2;
        text_draw_centered_large(x4, label_y((void *)x4, 118.0f, g_hud_scale_l04, half, 1), 0x80F0F0F0ULL, text, strlen(text));
    }

}
