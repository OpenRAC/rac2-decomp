#include "common.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l15[];
extern char g_menu_l15_row_payload[];
extern MenuPageItem g_menu_l15_row_table[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l15 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l15;

/* Builds the menu rows in level order and selects the current entry. */
int menu_build_rows(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l15_row_table[i].action = LIST_OPENS_PAGE;
        g_menu_l15_row_table[i].page = g_menu_l15_row_payload;
        g_menu_l15_row_table[i].text = g_menu_source_entries_l15[g_menu_entry_ids[i]].name;
        g_menu_l15_row_table[i].subtext = g_menu_source_entries_l15[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l15;
    g_menu_l15_row_table[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l15[++i]) {
        if (g_map_overlay_state_l15.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
