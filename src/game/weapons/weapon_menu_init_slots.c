#include "common.h"
#include "structs/hud.h"
#include "structs/weapon_row.h"

extern u32 g_radial_slot_count;
extern HudRingSlot **g_radial_menu_pages;
extern HudRingSlot *g_radial_pages_data __attribute__((sda));
extern u32 g_radial_menu_page_index __attribute__((sda));
extern u32 g_quick_select_items[] MACRO_ADDR;
extern HudRingSlot g_weapon_menu_slots_2[];

/* Sets up the eight weapon menu slots from the current weapon list. */
void weapon_menu_init_slots(void)
{
    int i;
    u32 weapon_id;
    WeaponRow *rec;

    g_radial_slot_count = 8;
    g_radial_menu_pages = &g_radial_pages_data;
    g_radial_menu_page_index = 0;
    for (i = 0; i < 8; i++) {
        weapon_id = g_quick_select_items[i];
        rec = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[weapon_id]].is_weapon;
        g_weapon_menu_slots_2[i].choice = weapon_id;
        g_weapon_menu_slots_2[i].icon = rec->icon;
    }
}
