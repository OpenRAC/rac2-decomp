#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "globals/ship_weapon_menu_items.h"

#include "structs/ui_us2.h"
#include "structs/pad.h"
extern int g_ship_weapon_menu_depth __attribute__((sda)), g_ship_weapon_menu_enabled __attribute__((sda)), g_ship_weapon_menu_result __attribute__((sda));
extern int g_ship_weapon_menu_held __attribute__((sda));
extern int g_ship_weapon_menu_slots[4] __attribute__((sda));
extern int g_notice_owner MACRO_ADDR;
extern UiState *g_ui MACRO_ADDR;
extern char *g_ui_gp SDATA(D_001A8CFC);
typedef struct { char pad[0x1C0]; int flags; int pad2[2]; int state; } MenuInput;
extern void update_ship_weapon_menu_enable_us2(void), refresh_ship_weapon_menu_items_us2(void);
extern void circle_menu_position_label_us2(void *), circle_menu_set_enabled_us2(void *, int), circle_menu_set_selection_us2(void *, int);
extern int direction_list_update(void *, void *);
extern void direction_list_reset(void *);

extern void circle_menu_set_entry_mode_us2(char *, int, int);

extern ShipItem g_ship_items[];
extern ShipWeaponMenuItems g_ship_weapon_menu_items[];

/* refresh_ship_weapon_menu_items_us2, the v2.00 copy of refresh_ship_weapon_menu_items: the same four entries of the weapon
   wheel, without the name. */
void refresh_ship_weapon_menu_items_us2(void) {
    int i;
    int *ids;
    if (g_ui != 0) {
        ids = g_ship_weapon_menu_slots;
        for (i = 0; i < 4; i++) {
            int idx = ship_item_get_owned_level(ids[i]);
            if (idx >= 0) {
                g_ship_weapon_menu_items[i].second = g_ship_items[idx].icon;
                g_ship_weapon_menu_items[i].color = g_ship_items[idx].level >= 1 ? 0x6029A1FF : 0x60F0F0B0;
                circle_menu_set_entry_mode_us2(&g_ui->circle_menu, i, 0);
            } else {
                circle_menu_set_entry_mode_us2(&g_ui->circle_menu, i, 2);
            }
        }
    }
}

/* Runs the ship's weapon wheel: handles the button, picks a weapon and updates the circle menu. Returns the chosen item or -1. */
int update_ship_weapon_menu_us2(void) {
 int result, changed;
 if (g_ship_weapon_menu_depth == 0) return -1;
 if (g_notice_owner != 0) return -1;
 if (g_ui_gp != 0) {
  update_ship_weapon_menu_enable_us2();
  {
   int enabled = 0;
   switch (g_ship_weapon_menu_enabled) {
    case 0: return -1;
    case 1:
     changed = 0;
     refresh_ship_weapon_menu_items_us2();
     if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
      g_ship_weapon_menu_held = 1;
      g_pad_state.mode = 2;
     } else if (g_ship_weapon_menu_held != 0) {
      g_ship_weapon_menu_held = 0;
      changed = 1;
     }
     circle_menu_position_label_us2(&g_ui->circle_menu);
     enabled = g_ship_weapon_menu_held;
     break;
    default: changed = 0; break;
   }
   circle_menu_set_enabled_us2(&g_ui->circle_menu, enabled);
  }
  result = direction_list_update(&g_ui->direction_list, (MenuInput *)&g_pad_state);
  if (result >= 0 && ship_item_get_owned_level(g_ship_weapon_menu_slots[result]) < 0) result = -1;
  if (changed) {
   direction_list_reset(g_ui_gp + 0x3CD48);
   if (g_ship_weapon_menu_result < 0) g_ship_weapon_menu_result = result;
  }
  circle_menu_set_selection_us2(&g_ui->circle_menu, result);
  return changed ? result : -1;
 }
 g_ship_weapon_menu_depth--;
 if (g_ship_weapon_menu_depth < 0) g_ship_weapon_menu_depth = 0;
 return 0;
}
