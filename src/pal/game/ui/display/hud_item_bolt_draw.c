#include "common.h"
#include "structs/ui_pal.h"

extern char g_hud_float_params[];
extern int g_input_block_flag;
extern char *g_bolt_counter_base;
extern int g_radial_menu_layout_x __attribute__((sda));
extern int g_radial_menu_layout_y __attribute__((sda));
extern void UpdateViewContext(void);
extern unsigned int hud_get_ring_icon_alpha(void *);
extern void radial_menu_layout_items(void *, int, int, int);
extern void menu_noop_hook(void *);
extern void DrawBoltCounterPanel(void *);
extern void text_panel_draw_scaled(void *);
extern void resident_draw_bolt_counter_deltas(void);

/* Draws the item and bolt HUD once, using a temporary setting that is put back afterwards (PAL layout). */
void hud_item_bolt_draw_pal(UiHudParts *hud)
{
    float saved_scale;
    char *view;
    char *state = g_hud_float_params;
    saved_scale = *(float *)(state + 0xB0);
    *(float *)(state + 0xB0) = 0.62f;
    UpdateViewContext();
    if (g_input_block_flag == 0)
        radial_menu_layout_items(hud, g_radial_menu_layout_x, g_radial_menu_layout_y, hud_get_ring_icon_alpha(&hud->hud) >> 24);
    menu_noop_hook(hud);
    DrawBoltCounterPanel(&hud->hud);
    view = g_bolt_counter_base + 0x38000;
    *(int *)(view + 0x7A8C) = 0;
    *(int *)(view + 0x7A90) = 0;
    text_panel_draw_scaled(&hud->message_box);
    resident_draw_bolt_counter_deltas();
    *(float *)(state + 0xB0) = saved_scale;
    UpdateViewContext();
}
