#include "common.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "structs/vendor.h"

extern VendorState g_level_vendor_state;
extern float g_menu_slide_scale[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern int g_screen_width[] __attribute__((sda)), g_screen_height[] __attribute__((sda));
extern double __extendsfdf2(float);
extern int __cmpdf2(double, double);
extern double __subdf3(double, double);
extern int __fixdfsi(double);

/* Draws the row of item icons with a pulsing highlight box around the selected one, fading them at the edges. */
void shop_draw_item_icon_strip(void) {
    unsigned int colors[4];
    VendorState *model;
    int top;
    int bottom;
    int outer_top, outer_bottom, inner_top, inner_bottom;
    VendorState *loop_model;
    int y;
    int start;
    int initial_y;
    VendorState *scroll;
    int pulse;
    int relative;
    int x;
    int slot;
    int handle;
    int first_alpha;
    int second_alpha;
    unsigned int shade;
    double distance;
    unsigned int tint;
    initial_y = (int)(g_menu_slide_scale[0] * 185.0f + 0.5f);
    initial_y += g_is_pal_video[0] ? 4 : 0;
    gfx_set_scissor_clamped(48, 298, (int)(g_menu_slide_scale[0] * 120.0f + 0.5f), initial_y);
    scroll = &g_level_vendor_state;
    if (scroll->row_scroll < 0) scroll->row_scroll += 4;
    else if (scroll->row_scroll > 0) scroll->row_scroll -= 4;
    model = &g_level_vendor_state;
    pulse = subtract_integer_with_clamp(((model->timer * 4) & 63) - 32) + 64;
    if (model->rows.armor[model->selected].price > 0) {
        shade = pulse * 0x10202;
        outer_top = (int)(g_menu_slide_scale[0] * 123.0f + 0.5f);
        outer_bottom = (int)(g_menu_slide_scale[0] * 179.0f + 0.5f);
        outer_top += g_is_pal_video[0] ? 4 : 0; outer_bottom += g_is_pal_video[0] ? 4 : 0;
        DrawFramebufferRect(101, outer_top, 157, outer_bottom, g_screen_width[0], g_screen_height[0],
                      shade | 0x80000000u);
        inner_top = (int)(g_menu_slide_scale[0] * 125.0f + 0.5f);
        inner_bottom = (int)(g_menu_slide_scale[0] * 177.0f + 0.5f);
        inner_top += g_is_pal_video[0] ? 4 : 0; inner_bottom += g_is_pal_video[0] ? 4 : 0;
        DrawFramebufferRect(103, inner_top, 155, inner_bottom, g_screen_width[0], g_screen_height[0], 0x80442D00);
    }
    x = model->row_scroll - 63;
    for (relative = -3; relative < 5; relative++, x += 56) {
        loop_model = &g_level_vendor_state;
        slot = relative + loop_model->selected;
        if (slot < 0) continue;
        if (slot >= loop_model->row_count) continue;
        tint = 0xF0F0B0;
        handle = GetIconFrame(g_level_vendor_state.rows.armor[slot].text, 0);
        distance = __extendsfdf2(150.0f - (float)(x + 2));
        if (__cmpdf2(distance, 0.0) < 0) distance = __subdf3(0.0, distance);
        first_alpha = 128 - __fixdfsi(distance);
        distance = __extendsfdf2(150.0f - (float)(x + 40));
        if (__cmpdf2(distance, 0.0) < 0) distance = __subdf3(0.0, distance);
        second_alpha = 128 - __fixdfsi(distance);
        if (first_alpha < 0) first_alpha = 0;
        if (second_alpha < 0) second_alpha = 0;
        first_alpha <<= 24;
        second_alpha <<= 24;
        colors[1] = second_alpha | tint;
        colors[0] = first_alpha | tint;
        colors[3] = second_alpha | tint;
        colors[2] = first_alpha | tint;
        y = (int)(g_menu_slide_scale[0] * 129.0f + 0.5f);
        y += g_is_pal_video[0] ? 4 : 0;
        hud_draw_sprite_gradient(handle, x + 2, y, 40, (int)(g_menu_slide_scale[0] * 40.0f + 0.5f), colors);
    }
}
