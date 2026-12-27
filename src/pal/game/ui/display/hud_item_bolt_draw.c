#include "common.h"
#include "globals/view_params.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"

extern ViewParams g_view_params_l00;
extern int g_notice_owner_l00;
extern UiState *g_ui_l00;
extern int g_radial_menu_layout_x __attribute__((sda));
extern int g_radial_menu_layout_y __attribute__((sda));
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
    saved_scale = g_view_params_l00.fov;
    g_view_params_l00.fov = 0.62f;
    UpdateViewContext();
    if (g_notice_owner_l00 == 0)
        radial_menu_layout_items(hud, g_radial_menu_layout_x, g_radial_menu_layout_y, hud_get_ring_icon_alpha(&hud->hud) >> 24);
    menu_noop_hook(hud);
    DrawBoltCounterPanel(&hud->hud);
    g_ui_l00->wheel_alpha = 0;
    g_ui_l00->unk_3F358 = 0;
    text_panel_draw_scaled(&hud->message_box);
    resident_draw_bolt_counter_deltas();
    g_view_params_l00.fov = saved_scale;
    UpdateViewContext();
}
