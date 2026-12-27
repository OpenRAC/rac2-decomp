#include "common.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l11[];
extern char g_menu_item_payload[];
extern MenuPageItem g_owned_item_rows_2_l11[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l11 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l11;

/* Fills in the menu rows for the entries the player has, then selects the entry that is
   currently chosen. */
int menu_init_owned_item_rows(char *menu) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_owned_item_rows_2_l11[i].action = LIST_OPENS_PAGE;
        g_owned_item_rows_2_l11[i].page = g_menu_item_payload;
        g_owned_item_rows_2_l11[i].text = g_menu_source_entries_l11[g_menu_entry_ids[i]].name;
        g_owned_item_rows_2_l11[i].subtext = g_menu_source_entries_l11[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l11;
    g_owned_item_rows_2_l11[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l11[++i]) {
        if (g_map_overlay_state_l11.selected == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
