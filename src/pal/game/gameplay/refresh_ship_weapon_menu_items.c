#include "common.h"
#include "structs/ship_item.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"
#include "globals/ship_weapon_menu_items.h"

/* refresh_ship_weapon_menu_items_pal, PAL's refresh_ship_weapon_menu_items: the same C, where the menu offset
 * 0x3F138 becomes 0x3F860 and the store of the item id is gone. */
extern int g_ship_weapon_menu_slots[4] __attribute__((sda));
extern UiState *g_ui MACRO_ADDR;
extern void circle_menu_set_entry_mode_pal(char *, int, int);

extern ShipItem g_ship_items[];
extern ShipWeaponMenuItems g_ship_weapon_menu_items[];

/* Fills the four entries of the weapon wheel: a weapon that the player owns gets its icon, name and color, the others are hidden. */
void refresh_ship_weapon_menu_items_pal(void) {
    int i;
    int *ids;
    if (g_ui != 0) {
        ids = g_ship_weapon_menu_slots;
        for (i = 0; i < 4; i++) {
            int idx = ship_item_get_owned_level(ids[i]);
            if (idx >= 0) {
                g_ship_weapon_menu_items[i].second = g_ship_items[idx].icon;
                g_ship_weapon_menu_items[i].color = g_ship_items[idx].level >= 1 ? 0x6029A1FF : 0x60F0F0B0;
                circle_menu_set_entry_mode_pal(&g_ui->circle_menu, i, 0);
            } else {
                circle_menu_set_entry_mode_pal(&g_ui->circle_menu, i, 2);
            }
        }
    }
}
