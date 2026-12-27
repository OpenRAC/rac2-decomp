#include "common.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l17[];
extern char g_menu_row_payload_l17[];
extern MenuPageItem g_level_menu_rows_l17[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l17 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l17;

/* Fills the menu with one row for each id in the menu entry list (up to 28), ends the rows with
   a zero id and puts the cursor on the currently selected entry. Returns 0. */
int menu_build_level_rows_l17(char *menu) {
    int i, entry;
    int *row_list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_level_menu_rows_l17[i].action = LIST_OPENS_PAGE;
        g_level_menu_rows_l17[i].page = g_menu_row_payload_l17;
        g_level_menu_rows_l17[i].text = g_menu_source_entries_l17[g_menu_entry_ids[i]].name;
        g_level_menu_rows_l17[i].subtext = g_menu_source_entries_l17[g_menu_entry_ids[i]].subtext;
    }
    row_list = g_map_id_list_l17;
    g_level_menu_rows_l17[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = row_list[0]; entry; entry = g_map_id_list_l17[++i]) {
        if (g_map_overlay_state_l17.selected == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
