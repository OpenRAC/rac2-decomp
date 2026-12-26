#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"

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
extern void tab_screen_set_enabled_us2(void *, int);
extern int item_list_screen_get_selected_us2(unsigned char *);
extern int menu_get_word_360_us2(char *);

/* Copies two fields of the selected weapon record into the preview object and the object found for the current selection. (USA v2.00) */
int item_help_text_update_us2(char *object)
{
    char *target;
    int i;

    if (g_ui != 0) {
        tab_screen_set_enabled_us2(&g_ui->tab_screen, 1);
        i = item_list_screen_get_selected_us2(&g_ui->item_list_screen);
        {
            ClassRecord *r = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
            int v = r->f42;
            UiItemListScreen *a = &g_ui->item_list_screen;
            *(int *)(object + 0x34) = v;
            target = menu_get_word_360_us2(a);
        }
        i = item_list_screen_get_selected_us2(&g_ui->item_list_screen);
        *(int *)(target + 0x58) = g_weapon_table[g_item_slot_to_record[i]].unk_06;
    }
    return 0;
}
