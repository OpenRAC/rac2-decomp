#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "globals/ship_weapon_menu_items.h"

#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/ui.h"
extern int g_ship_weapon_menu_depth __attribute__((sda)), g_ship_weapon_menu_enabled __attribute__((sda)), g_ship_weapon_menu_result __attribute__((sda));
extern int g_ship_weapon_menu_held __attribute__((sda));
extern int g_ship_weapon_menu_slots[4] __attribute__((sda));
extern int g_notice_owner MACRO_ADDR;
extern UiState *g_ui MACRO_ADDR;
extern char *g_ui_gp SDATA(D_001A8CFC);
extern void update_ship_weapon_menu_enable_kr(void), refresh_ship_weapon_menu_items_kr(void);
extern void circle_menu_position_label_kr(void *), circle_menu_set_enabled_us2(void *, int), circle_menu_set_selection_us2(void *, int);
extern void circle_menu_position_label_kr(void *), circle_menu_set_enabled_us2(void *, int), circle_menu_set_selection_kr(void *, int);
extern void circle_menu_position_label_kr(void *), circle_menu_set_enabled_kr(void *, int), circle_menu_set_selection_us2(void *, int);
extern void circle_menu_position_label_kr(void *), circle_menu_set_enabled_kr(void *, int), circle_menu_set_selection_kr(void *, int);
extern int direction_list_update(void *, void *);

extern void circle_menu_set_entry_mode_kr(char *, int, int);

extern ShipItem g_ship_items[];
extern ShipWeaponMenuItems g_ship_weapon_menu_items[];

/* The Korean copy of refresh_ship_weapon_menu_items. */
void refresh_ship_weapon_menu_items_kr(void) {
    int i;
    int *ids;
    if (g_ui != 0) {
        ids = g_ship_weapon_menu_slots;
        for (i = 0; i < 4; i++) {
            int idx = ship_item_get_owned_level(ids[i]);
            if (idx >= 0) {
                g_ship_weapon_menu_items[i].second = g_ship_items[idx].icon;
                g_ship_weapon_menu_items[i].color = g_ship_items[idx].level >= 1 ? 0x6029A1FF : 0x60F0F0B0;
                circle_menu_set_entry_mode_kr(&g_ui->circle_menu, i, 0);
            } else {
                circle_menu_set_entry_mode_kr(&g_ui->circle_menu, i, 2);
            }
        }
    }
}

/* Runs the ship's weapon wheel: handles the button, picks a weapon and updates the circle menu. Returns the chosen item or -1. */
int update_ship_weapon_menu_kr(void) {
 int selection, released;
 if (g_ship_weapon_menu_depth == 0) return -1;
 if (g_notice_owner != 0) return -1;
 if (g_ui_gp != 0) {
  update_ship_weapon_menu_enable_kr();
  {
   int show_menu = 0;
   switch (g_ship_weapon_menu_enabled) {
    case 0: return -1;
    case 1:
     released = 0;
     refresh_ship_weapon_menu_items_kr();
     if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
      g_ship_weapon_menu_held = 1;
      g_pad_state.mode = 2;
     } else if (g_ship_weapon_menu_held != 0) {
      g_ship_weapon_menu_held = 0;
      released = 1;
     }
     circle_menu_position_label_kr(&g_ui->circle_menu);
     show_menu = g_ship_weapon_menu_held;
     break;
    default: released = 0; break;
   }
   circle_menu_set_enabled_kr(&g_ui->circle_menu, show_menu);
  }
  selection = direction_list_update(&g_ui->direction_list, (PadState *)&g_pad_state);
  if (selection >= 0 && ship_item_get_owned_level(g_ship_weapon_menu_slots[selection]) < 0) selection = -1;
  if (released) {
   direction_list_reset(g_ui_gp + 0x3CD48);
   if (g_ship_weapon_menu_result < 0) g_ship_weapon_menu_result = selection;
  }
  circle_menu_set_selection_kr(&g_ui->circle_menu, selection);
  return released ? selection : -1;
 }
 g_ship_weapon_menu_depth--;
 if (g_ship_weapon_menu_depth < 0) g_ship_weapon_menu_depth = 0;
 return 0;
}
