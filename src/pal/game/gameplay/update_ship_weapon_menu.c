#include "common.h"
#include "game/gameplay.h"

#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/ui.h"
extern int g_ship_weapon_menu_depth __attribute__((sda)), g_ship_weapon_menu_enabled __attribute__((sda)), g_ship_weapon_menu_result __attribute__((sda));
extern int g_ship_weapon_menu_held __attribute__((sda));
extern int g_ship_weapon_menu_slots[4] __attribute__((sda));
extern int g_notice_owner MACRO_ADDR;
extern UiState *g_ui MACRO_ADDR;
extern char *g_ui_gp SDATA(D_001A8CFC);
extern void update_ship_weapon_menu_enable_pal(void), refresh_ship_weapon_menu_items_pal(void);
extern void circle_menu_position_label_pal(void *), circle_menu_set_enabled_pal(void *, int), circle_menu_set_selection_pal(void *, int);
extern int direction_list_update_pal(void *, void *);

/* Updates the mission select menu each frame and returns the chosen mission when the button is released, else -1. */
int update_ship_weapon_menu_pal(void) {
 int selection, released;
 if (g_ship_weapon_menu_depth == 0) return -1;
 if (g_notice_owner != 0) return -1;
 if (g_ui_gp != 0) {
  update_ship_weapon_menu_enable_pal();
  {
   int show_menu = 0;
   switch (g_ship_weapon_menu_enabled) {
    case 0: return -1;
    case 1:
     released = 0;
     refresh_ship_weapon_menu_items_pal();
     if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
      g_ship_weapon_menu_held = 1;
      g_pad_state.mode = 2;
     } else if (g_ship_weapon_menu_held != 0) {
      g_ship_weapon_menu_held = 0;
      released = 1;
     }
     circle_menu_position_label_pal(&g_ui->circle_menu);
     show_menu = g_ship_weapon_menu_held;
     break;
    default: released = 0; break;
   }
   circle_menu_set_enabled_pal(&g_ui->circle_menu, show_menu);
  }
  selection = direction_list_update_pal(&g_ui->direction_list, (PadState *)&g_pad_state);
  if (selection >= 0 && ship_item_get_owned_level(g_ship_weapon_menu_slots[selection]) < 0) selection = -1;
  if (released) {
   direction_list_reset(g_ui_gp + 0x3CDF8);
   if (g_ship_weapon_menu_result < 0) g_ship_weapon_menu_result = selection;
  }
  circle_menu_set_selection_pal(&g_ui->circle_menu, selection);
  return released ? selection : -1;
 }
 g_ship_weapon_menu_depth--;
 if (g_ship_weapon_menu_depth < 0) g_ship_weapon_menu_depth = 0;
 return 0;
}
