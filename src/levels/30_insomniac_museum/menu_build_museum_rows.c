#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l30[];
extern char g_museum_row_payload[];
extern MenuPageItem g_museum_menu_rows[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l30 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l30;

/* Fills in the museum menu entries in order and selects the one that matches the current choice. */
int menu_build_museum_rows(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_museum_menu_rows[i].action = LIST_OPENS_PAGE;
        g_museum_menu_rows[i].page = g_museum_row_payload;
        g_museum_menu_rows[i].text = g_menu_source_entries_l30[g_visited_level_order[i]].name;
        g_museum_menu_rows[i].subtext = g_menu_source_entries_l30[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l30;
    g_museum_menu_rows[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l30[++i]) {
        if (g_map_overlay_state_l30.level == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
