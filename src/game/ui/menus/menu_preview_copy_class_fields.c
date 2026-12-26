#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"

/* Copies two fields of the current class record (picked by func_00343560 through the
 * D_00139568 index table) into the object and its target. */
typedef struct {
    char pad00[6];
    short f06;
    char pad08[0x3A];
    short f42;
    char pad44[0x9C];
} ClassRecord;

extern UiState *g_ui __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];

extern void tab_screen_set_enabled(void *, int);
extern int item_list_screen_get_selected(unsigned char *);
extern int item_list_screen_get_extra_value(char *);

/* Copies one field of the selected item's weapon record to object + 0x34 and another to offset
   0x58 of the item menu's extra data. Does nothing without resident menu data; returns 0. */
int item_help_text_update(char *object)
{
    char *extra_data;
    int item_id;

    if (g_ui != 0) {
        tab_screen_set_enabled(&g_ui->tab_screen, 1);
        item_id = item_list_screen_get_selected(&g_ui->item_list_screen);
        {
            ClassRecord *weapon = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[item_id]].is_weapon;
            int value = weapon->f42;
            UiItemListScreen *item_menu = &g_ui->item_list_screen;
            *(int *)(object + 0x34) = value;
            extra_data = item_list_screen_get_extra_value(item_menu);
        }
        item_id = item_list_screen_get_selected(&g_ui->item_list_screen);
        *(int *)(extra_data + 0x58) = g_weapon_table[g_item_slot_to_record[item_id]].unk_06;
    }
    return 0;
}
