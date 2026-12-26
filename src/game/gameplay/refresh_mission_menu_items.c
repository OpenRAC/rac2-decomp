#include "common.h"
#include "structs/ship_item.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "globals/ship_weapon_menu_items.h"

/* Update the ship's weapon wheel and return a completed selection.
 * The four table entries are also read by refresh_ship_weapon_menu_items's bounded loop. */
extern int g_ship_weapon_menu_depth __attribute__((sda)), g_ship_weapon_menu_enabled __attribute__((sda)), g_ship_weapon_menu_result __attribute__((sda));
extern int g_ship_weapon_menu_held __attribute__((sda));
extern int g_ship_weapon_menu_slots[4] __attribute__((sda));
extern int g_notice_owner MACRO_ADDR;
extern UiState *g_ui MACRO_ADDR;
extern char *g_ui_gp SDATA(D_001A8CFC);
typedef struct { char pad[0x1C0]; int flags; int pad2[2]; int state; } MenuInput;
extern void update_ship_weapon_menu_enable(void), refresh_ship_weapon_menu_items(void);
extern void circle_menu_position_label(void *), circle_menu_set_enabled(void *, int), circle_menu_set_selection(void *, int);
extern int direction_list_update(void *, void *);
extern void direction_list_reset(void *);
extern void circle_menu_set_entry_mode(char *, int, int);

extern ShipItem g_ship_items[];
extern ShipWeaponMenuItems g_ship_weapon_menu_items[];

/* Fills the four entries of the weapon wheel: a weapon that the player owns gets its icon, name and
 * color (yellow for an upgrade), the others are hidden (mode 2). */
void refresh_ship_weapon_menu_items(void) {
    int i;
    int *ids;
    if (g_ui != 0) {
        ids = g_ship_weapon_menu_slots;
        for (i = 0; i < 4; i++) {
            int idx = ship_item_get_owned_level(ids[i]);
            if (idx >= 0) {
                g_ship_weapon_menu_items[i].second = g_ship_items[idx].icon;
                g_ship_weapon_menu_items[i].unk_010 = g_ship_items[idx].name_text;
                g_ship_weapon_menu_items[i].color = g_ship_items[idx].level >= 1 ? 0x6029A1FF : 0x60F0F0B0;
                circle_menu_set_entry_mode(&g_ui->circle_menu, i, 0);
            } else {
                circle_menu_set_entry_mode(&g_ui->circle_menu, i, 2);
            }
        }
    }
}
/* Runs the ship's weapon wheel for one frame: it is shown while triangle
   is held, and releasing the button picks the direction under the stick or d-pad. Returns that
   index (0 to 3, or -1 for a weapon that the player does not own) on release and -1 otherwise. With no level data
   loaded it counts down the menu depth and returns 0. */
int update_ship_weapon_menu(void) {
 int selection, released;
 if (g_ship_weapon_menu_depth == 0) return -1;
 if (g_notice_owner != 0) return -1;
 if (g_ui_gp != 0) {
  update_ship_weapon_menu_enable();
  {
   int show_menu = 0;
   switch (g_ship_weapon_menu_enabled) {
    case 0: return -1;
    case 1:
     released = 0;
     refresh_ship_weapon_menu_items();
     if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
      g_ship_weapon_menu_held = 1;
      g_pad_state.mode = 2;
     } else if (g_ship_weapon_menu_held != 0) {
      g_ship_weapon_menu_held = 0;
      released = 1;
     }
     circle_menu_position_label(&g_ui->circle_menu);
     show_menu = g_ship_weapon_menu_held;
     break;
    default: released = 0; break;
   }
   circle_menu_set_enabled(&g_ui->circle_menu, show_menu);
  }
  selection = direction_list_update(&g_ui->direction_list, (MenuInput *)&g_pad_state);
  if (selection >= 0 && ship_item_get_owned_level(g_ship_weapon_menu_slots[selection]) < 0) selection = -1;
  if (released) {
   direction_list_reset(g_ui_gp + 0x3C950);
   if (g_ship_weapon_menu_result < 0) g_ship_weapon_menu_result = selection;
  }
  circle_menu_set_selection(&g_ui->circle_menu, selection);
  return released ? selection : -1;
 }
 g_ship_weapon_menu_depth--;
 if (g_ship_weapon_menu_depth < 0) g_ship_weapon_menu_depth = 0;
 return 0;
}
