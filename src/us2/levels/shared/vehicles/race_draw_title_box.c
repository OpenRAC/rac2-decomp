#include "common.h"
#include "enums/text_id_us2.h"
#include "hud_scale.h"
#include "game/text.h"
#include "game/render.h"

/* race_draw_title_box_us2 (USA v2.00, levels 4 and 11): draws a framed menu box titled
   0xA41, a highlight bar sized to the width of label 0x2DC2 (at least the box width), and
   that label centred below it. The coordinates go through the hud_scale_y_with and hud_label_y_with
   helpers, whose display-mode tests have no effect on the result. The bar's scale is read
   twice, once into s2 before the edges are computed, as retail loads it there. */

extern float g_hud_scale_l04 MACRO_ADDR;
extern int g_screen_width MACRO_ADDR;
extern int g_box_margin SDATA(D_001B0ACC);
extern void hud_draw_box_frame_us2(int alpha, int color, float top, float bottom, float left, float right);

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

void race_draw_title_box_us2(void) {
    MenuBox box;
    float s, s2, half, bx, kx, ky;
    int w, left, right, center, on, x1, y1, x4, y4;

    half = 0.5f;
    bx = 222.0f;
    on = 1;
    s = g_hud_scale_l04;
    FontSetWindow(&box, hud_scale_y_with(bx, s, half, on), hud_scale_y_with(479.0f, s, half, on), 44, 468, 256, hud_scale_y_with(299.0f, s, half, on), 16, 3);
    kx = 263.0f;
    box.flags |= 4;
    text_draw_window_medium(&box, (int)0x80F0F0F0, GetLocalizedString(TEXT_HOVERBIKE_CONTROLS), -1);
    w = text_measure_width_second_set(GetLocalizedString(TEXT_PRESS_THE_BUTTON_TO_START), -1);
    if (w < box.width)
        w = box.width;
    center = g_screen_width >> 1;
    s2 = g_hud_scale_l04;
    left = center - (w >> 1) - g_box_margin;
    right = center + (w >> 1) + g_box_margin;
    x1 = hud_scale_y_with(kx, s2, half, on);
    ky = 371.0f;
    y1 = hud_scale_y_with(ky, s2, half, on);
    gfx_draw_rounded_box(x1, y1, left, right, 96, 0x60442D00);
    s = g_hud_scale_l04;
    hud_draw_box_frame_us2(96, 0x55F0C070, (float)hud_scale_y_with(kx, s, half, on), (float)hud_scale_y_with(ky, s, half, on), (float)left, (float)right);
    box.flags &= ~4;
    text_draw_window_medium(&box, (int)0x80F0F0F0, GetLocalizedString(TEXT_HOVERBIKE_CONTROLS), -1);
    x4 = g_screen_width / 2;
    y4 = hud_label_y_with((void *)x4, 349.0f, g_hud_scale_l04, half, on);
    text_draw_centered_medium(x4, y4, (int)0x80F0F0F0, GetLocalizedString(TEXT_PRESS_THE_BUTTON_TO_START), -1);
}
