#include "names.h"
/* func_L04_00416E38 (levels 04 and 11): the menu box with its two labels. The box corners go
   through menu_coord; the two label ys go through label_y, whose block end after each conversion
   gives retail's registers for x4 and y4. */
#include "common.h"

extern float g_race_hud_layout_scale __attribute__((sda));
extern int g_race_hud_mode __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern void gfx_draw_rounded_box(int, int, int, int, int, int);
extern void hud_draw_box_frame(float, float, float, float, int, int);
extern void FontSetWindow(void *, int, int, int, int, int, int, int, int);
extern char *GetLocalizedString(int);
extern void text_draw_window_medium(void *, unsigned long long, char *, int);
extern int text_draw_centered_medium(int, int, unsigned long long, char *, int);

/* The dead-test HUD rounding helper (allowed by owner ruling; master precedent
   src/game/render/page_viewer_draw_short.c). */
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

/* Draws a menu box with two text labels on it. */
void menu_draw_box_two_labels(void) {
    char window[32];
    float hud_scale, half, bottom_base, top_base;
    int top, bottom, window_top, window_bottom, center_x, title_y, active_mode;

    half = 0.5f;
    active_mode = 1;
    top_base = 263.0f;
    hud_scale = g_race_hud_layout_scale;
    top = menu_coord(top_base, hud_scale, half, active_mode);
    bottom_base = 371.0f;
    bottom = menu_coord(bottom_base, hud_scale, half, active_mode);
    gfx_draw_rounded_box(top, bottom, 130, 384, 96, 0x60442D00);
    hud_scale = g_race_hud_layout_scale;
    hud_draw_box_frame((float)menu_coord(top_base, hud_scale, half, active_mode), (float)menu_coord(bottom_base, hud_scale, half, active_mode),
                  130.0f, 384.0f, 96, 0x55F0C070);
    hud_scale = g_race_hud_layout_scale;
    window_top = menu_coord(222.0f, hud_scale, half, active_mode);
    window_bottom = label_y((void *)window_top, 479.0f, hud_scale, half, 1);
    FontSetWindow(window, window_top, window_bottom, 44, 468, 256, 299, 16, 3);
    text_draw_window_medium(window, (int)0x80F0F0F0, GetLocalizedString(0xA41), -1);
    center_x = g_screen_width / 2;
    title_y = label_y((void *)center_x, 349.0f, g_race_hud_layout_scale, half, 1);
    text_draw_centered_medium(center_x, title_y, (int)0x80F0F0F0, GetLocalizedString(0x2F2C), -1);
}
