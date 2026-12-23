#include "names.h"
/* func_L04_00417028 (levels 04 and 11): the timer box. It formats the elapsed time, draws the box
   (corners through menu_coord) and the centred text, whose y goes through label_y. */
#include "include_asm.h"
#include "names.h"

extern int g_current_lap __attribute__((sda));
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern int func_001157AC(char *);
extern void gfx_draw_rounded_box(int, int, int, int, int, int);
extern void hud_draw_box_frame(float, float, float, float, int, int);
extern int text_draw_centered_large(int, int, unsigned long long, char *, int);
extern int D_L04_001B0920_gp __asm__("D_L04_001B0920__gp") __attribute__((section(".sdata")));
extern char g_str_race_time_label_format[];
extern char g_str_race_time_label_format_alt[];
extern float g_race_hud_layout_scale __attribute__((sda));
extern int g_screen_width __attribute__((sda));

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

/* Draws the race timer box with the elapsed time as text. */
void DrawRaceTimerHud(void) {
    float hud_scale, half, top_base, bottom_base;
    int top, bottom, center_x, text_y, active_mode;
    float top_f, bottom_f;
    char text[64], lap_label[64];
    sprintf(lap_label, GetLocalizedString(0x2F82), g_current_lap);
    if (D_L04_001B0920_gp / 60 % 60 < 10)
        sprintf(text, g_str_race_time_label_format, lap_label, GetLocalizedString(0x2F83), D_L04_001B0920_gp / 216000, D_L04_001B0920_gp / 3600 % 60, D_L04_001B0920_gp / 60 % 60, D_L04_001B0920_gp / 6 % 10);
    else
        sprintf(text, g_str_race_time_label_format_alt, lap_label, GetLocalizedString(0x2F83), D_L04_001B0920_gp / 216000, D_L04_001B0920_gp / 3600 % 60, D_L04_001B0920_gp / 60 % 60, D_L04_001B0920_gp / 6 % 10);
    active_mode = 1;
    half = 0.5f;
    top_base = 112.0f;
    hud_scale = g_race_hud_layout_scale;
    top = menu_coord(top_base, hud_scale, half, active_mode);
    bottom_base = 142.0f;
    bottom = menu_coord(bottom_base, hud_scale, half, active_mode);
    gfx_draw_rounded_box(top, bottom, 50, g_screen_width - 50, 96, 0x60442D00);
    hud_scale = g_race_hud_layout_scale;
    top_f = (float)menu_coord(top_base, hud_scale, half, active_mode);
    bottom_f = (float)menu_coord(bottom_base, hud_scale, half, active_mode);
    hud_draw_box_frame(top_f, bottom_f, 50.0f, (float)(g_screen_width - 50), 96, 0x55F0C070);
    center_x = g_screen_width / 2;
    text_y = label_y((void *)center_x, 118.0f, g_race_hud_layout_scale, half, 1);
    text_draw_centered_large(center_x, text_y, 0x80F0F0F0ULL, text, func_001157AC(text));
}
