#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l07[];
extern char g_level_select_payload[];
extern MenuPageItem g_level_select_init_entries[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l07 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l07;

/* Fills the level menu rows from the level order list and selects the row for the current level. */
int menu_init_level_select_rows_l07(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_level_select_init_entries[i].action = LIST_OPENS_PAGE;
        g_level_select_init_entries[i].page = g_level_select_payload;
        g_level_select_init_entries[i].text = g_menu_source_entries_l07[g_visited_level_order[i]].name;
        g_level_select_init_entries[i].subtext = g_menu_source_entries_l07[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l07;
    g_level_select_init_entries[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l07[++i]) {
        if (g_map_overlay_state_l07.level == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
