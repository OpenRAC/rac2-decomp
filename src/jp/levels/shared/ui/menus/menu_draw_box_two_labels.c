#include "common.h"
#include "enums/text_id_pal.h"
#include "hud_scale.h"
#include "game/text.h"
#include "game/render.h"
extern int text_measure_width_third_set_l00_jp(char *text, int length);
extern void text_draw_window_small_l00_jp(void *layout, u64 style, void *text, int length);
extern int text_draw_centered_small_l00_jp(int, int y, u64 style, void *text, int length);

/* race_draw_title_box_jp (PAL, levels 4 and 11): the Japanese copy of v2.00's race_draw_title_box_jp
   (src/us2/levels/shared/vehicles/race_draw_title_box.c), with PAL's text id for the label. It draws a framed
   menu box titled 0xA41, a highlight bar sized to the width of label 0xE51 (at least the box
   width), and that label centred below it. The coordinates go through the hud_scale_y_with and hud_label_y_with
   helpers, whose display-mode tests have no effect on the result. The bar's scale is read twice,
   once into s2 before the edges are computed, as retail loads it there. */

extern float g_hud_scale_l04 MACRO_ADDR;
extern int g_screen_width MACRO_ADDR;
extern int g_box_margin SDATA(D_001B0ACC);
extern void hud_draw_box_frame_jp(int alpha, int color, float top, float bottom, float left, float right);

typedef struct {
    u8 pad[0xC];
    s16 width;
    u8 pad2[4];
    u16 flags;
    u8 rest[0xC];
} MenuBox;

extern int g_race_hud_mode __attribute__((sda));
HUD_SCALE_Y_WITH(g_race_hud_mode)

HUD_LABEL_Y_WITH(g_race_hud_mode)

/* Draws a framed menu box with a title, a highlight bar and a label below it. */
void race_draw_title_box_jp(void) {
    MenuBox box;
    float s, s2, half, bx, kx, bottom_base;
    int w, left, right, center, active_mode, top, bottom, center_x, title_y;

    half = 0.5f;
    bx = 222.0f;
    active_mode = 1;
    s = g_hud_scale_l04;
    FontSetWindow(&box, hud_scale_y_with(bx, s, half, active_mode), hud_scale_y_with(479.0f, s, half, active_mode), 44, 468, 256, hud_scale_y_with(299.0f, s, half, active_mode), 16, 3);
    kx = 263.0f;
    box.flags |= 4;
    text_draw_window_small_l00_jp(&box, (int)0x80F0F0F0, GetLocalizedString(TEXT_HOVERBIKE_CONTROLS), -1);
    w = text_measure_width_third_set_l00_jp(GetLocalizedString(TEXT_PRESS_THE_BUTTON_TO_START), -1);
    if (w < box.width)
        w = box.width;
    center = g_screen_width >> 1;
    s2 = g_hud_scale_l04;
    left = center - (w >> 1) - g_box_margin;
    right = center + (w >> 1) + g_box_margin;
    top = hud_scale_y_with(kx, s2, half, active_mode);
    bottom_base = 371.0f;
    bottom = hud_scale_y_with(bottom_base, s2, half, active_mode);
    gfx_draw_rounded_box(top, bottom, left, right, 96, 0x60442D00);
    s = g_hud_scale_l04;
    hud_draw_box_frame_jp(96, 0x55F0C070, (float)hud_scale_y_with(kx, s, half, active_mode), (float)hud_scale_y_with(bottom_base, s, half, active_mode), (float)left, (float)right);
    box.flags &= ~4;
    text_draw_window_small_l00_jp(&box, (int)0x80F0F0F0, GetLocalizedString(TEXT_HOVERBIKE_CONTROLS), -1);
    center_x = g_screen_width / 2;
    title_y = hud_label_y_with((void *)center_x, 349.0f, g_hud_scale_l04, half, active_mode);
    text_draw_centered_small_l00_jp(center_x, title_y, (int)0x80F0F0F0, GetLocalizedString(TEXT_PRESS_THE_BUTTON_TO_START), -1);
}
