#include "common.h"
#include "structs/ui_pal.h"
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
extern void tab_screen_set_enabled_pal(void *, int);
extern int item_list_screen_get_selected_pal(unsigned char *);
extern int menu_get_word_360_pal(char *);

/* Enables the preview tab menu and copies the selected weapon record fields into the preview object (PAL). */
int item_help_text_update_pal(char *object)
{
    char *target;
    int i;

    if (g_ui != 0) {
        tab_screen_set_enabled_pal(&g_ui->tab_screen, 1);
        i = item_list_screen_get_selected_pal(&g_ui->item_list_screen);
        {
            ClassRecord *r = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
            int v = r->f42;
            UiItemListScreen *a = &g_ui->item_list_screen;
            *(int *)(object + 0x34) = v;
            target = menu_get_word_360_pal(a);
        }
        i = item_list_screen_get_selected_pal(&g_ui->item_list_screen);
        *(int *)(target + 0x58) = g_weapon_table[g_item_slot_to_record[i]].unk_06;
    }
    return 0;
}
