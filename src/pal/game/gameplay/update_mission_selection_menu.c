#include "common.h"
#include "game/gameplay.h"

#include "structs/ui_pal.h"
#include "structs/pad.h"
extern int g_ship_weapon_menu_depth __attribute__((sda)), g_ship_weapon_menu_enabled __attribute__((sda)), g_ship_weapon_menu_result __attribute__((sda));
extern int g_ship_weapon_menu_held __attribute__((sda));
extern int g_ship_weapon_menu_slots[4] __attribute__((sda));
extern int g_notice_owner MACRO_ADDR;
extern UiState *g_ui MACRO_ADDR;
extern char *g_ui_gp SDATA(D_001A8CFC);
typedef struct { char pad[0x1C0]; int flags; int pad2[2]; int state; } MenuInput;
extern void update_ship_weapon_menu_enable_pal(void), refresh_ship_weapon_menu_items_pal(void);
extern void circle_menu_position_label_pal(void *), circle_menu_set_enabled_pal(void *, int), circle_menu_set_selection_pal(void *, int);
extern int direction_list_update_pal(void *, void *);
extern void direction_list_reset(void *);

/* Updates the mission select menu each frame and returns the chosen mission when the button is released, else -1. */
int update_ship_weapon_menu_pal(void) {
 int result, changed;
 if (g_ship_weapon_menu_depth == 0) return -1;
 if (g_notice_owner != 0) return -1;
 if (g_ui_gp != 0) {
  update_ship_weapon_menu_enable_pal();
  {
   int enabled = 0;
   switch (g_ship_weapon_menu_enabled) {
    case 0: return -1;
    case 1:
     changed = 0;
     refresh_ship_weapon_menu_items_pal();
     if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
      g_ship_weapon_menu_held = 1;
      g_pad_state.mode = 2;
     } else if (g_ship_weapon_menu_held != 0) {
      g_ship_weapon_menu_held = 0;
      changed = 1;
     }
     circle_menu_position_label_pal(&g_ui->circle_menu);
     enabled = g_ship_weapon_menu_held;
     break;
    default: changed = 0; break;
   }
   circle_menu_set_enabled_pal(&g_ui->circle_menu, enabled);
  }
  result = direction_list_update_pal(&g_ui->direction_list, (MenuInput *)&g_pad_state);
  if (result >= 0 && ship_item_get_owned_level(g_ship_weapon_menu_slots[result]) < 0) result = -1;
  if (changed) {
   direction_list_reset(g_ui_gp + 0x3CDF8);
   if (g_ship_weapon_menu_result < 0) g_ship_weapon_menu_result = result;
  }
  circle_menu_set_selection_pal(&g_ui->circle_menu, result);
  return changed ? result : -1;
 }
 g_ship_weapon_menu_depth--;
 if (g_ship_weapon_menu_depth < 0) g_ship_weapon_menu_depth = 0;
 return 0;
}
