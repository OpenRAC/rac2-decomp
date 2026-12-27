#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"
#include "game/ui.h"
#include "structs/special_page.h"


extern UiState *g_ui __attribute__((sda));

/* Copies one field of the selected item's weapon record to object + 0x34 and another to offset
   0x58 of the item menu's extra data. Does nothing without resident menu data; returns 0. */
int item_help_text_update(UiItemList *object)
{
    UiItemList *extra_data;
    int item_id;

    if (g_ui != 0) {
        tab_screen_set_enabled(&g_ui->tab_screen, 1);
        item_id = item_list_screen_get_selected(&g_ui->item_list_screen);
        {
            ClassRecord *weapon = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[item_id]].is_weapon;
            int value = weapon->f42;
            UiItemListScreen *item_menu = &g_ui->item_list_screen;
            object->ids[3] = value;
            extra_data = (UiItemList *)item_list_screen_get_extra_value(item_menu);
        }
        item_id = item_list_screen_get_selected(&g_ui->item_list_screen);
        extra_data->ids[12] = g_weapon_table[g_item_slot_to_record[item_id]].unk_06;
    }
    return 0;
}
