#include "common.h"
#include "structs/ui_pal.h"
#include "structs/hero.h"

extern UiState *g_ui;
extern int g_ship_weapon_menu_depth __attribute__((sda));
extern int g_ship_weapon_menu_enabled __attribute__((sda));
extern int g_notice_owner;
extern void circle_menu_draw_pal(void *);

/* module_l00_call_handler_2_pal, the PAL copy of resident_circle_menu_draw: the same C with one more
   test, g_hero.move_lock_timer (the halfword counter other units set to 8) must be zero,
   and the callee becomes circle_menu_draw_pal at offset 0x3F860. */
void module_l00_call_handler_2_pal(void) {
    if (g_ship_weapon_menu_depth != 0 && g_hero.move_lock_timer == 0 && g_notice_owner == 0 && g_ship_weapon_menu_enabled != 0 && g_ui != 0)
        circle_menu_draw_pal(&g_ui->circle_menu);
}
