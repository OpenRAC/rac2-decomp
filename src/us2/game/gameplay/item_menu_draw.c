#include "common.h"
#include "structs/weapon_row.h"

extern void gfx_draw_screen_element_stored(void *a0);
extern void text_label_draw(void *a0);
extern void menu_list_draw_entries(void *a0);
extern int menu_list_get_selected_id(void *a0);
extern char *GetLocalizedString(int);
extern void hud_set_widget_field_b(void *a0, int a1);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];

/* Draws the item menu: its frame, title, the item list, and the name of the selected item (USA v2.00 copy). */
void item_menu_draw_us2(char *self)
{
    int slot;
    char *record;

    if (*(int *)(self + 0x2C0) != 0) {
        gfx_draw_screen_element_stored(self);
        gfx_draw_screen_element_stored(self + 0x4C);
        gfx_draw_screen_element_stored(self + 0x98);
        text_label_draw(self + 0x1B0);
        menu_list_draw_entries(self + 0x2C8);
        slot = menu_list_get_selected_id(self + 0x2C8);
        record = (char *)&g_weapon_table[g_item_slot_to_record[slot]].is_weapon;
        hud_set_widget_field_b(self + 0x208, GetLocalizedString(*(int *)(record + 8)));
        text_label_draw(self + 0x208);
        text_label_draw(self + 0x260);
    }
}
