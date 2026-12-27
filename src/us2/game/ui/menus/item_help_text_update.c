#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"
#include "structs/ui.h"

typedef struct {
    char pad00[6];
    short f06;
    char pad08[0x3A];
    short f42;
    char pad44[0x9C];
} ClassRecord;
extern UiState *g_ui __attribute__((sda));
extern void tab_screen_set_enabled_us2(void *, int);
extern int item_list_screen_get_selected_us2(unsigned char *);
extern int menu_get_word_360_us2(char *);

/* Copies two fields of the selected weapon record into the preview object and the object found for the current selection. (USA v2.00) */
int item_help_text_update_us2(UiItemList *object)
{
    UiItemList *extra_data;
    int item_id;

    if (g_ui != 0) {
        tab_screen_set_enabled_us2(&g_ui->tab_screen, 1);
        item_id = item_list_screen_get_selected_us2(&g_ui->item_list_screen);
        {
            ClassRecord *weapon = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[item_id]].is_weapon;
            int value = weapon->f42;
            UiItemListScreen *item_menu = &g_ui->item_list_screen;
            object->ids[3] = value;
            extra_data = menu_get_word_360_us2(item_menu);
        }
        item_id = item_list_screen_get_selected_us2(&g_ui->item_list_screen);
        extra_data->ids[12] = g_weapon_table[g_item_slot_to_record[item_id]].unk_06;
    }
    return 0;
}
