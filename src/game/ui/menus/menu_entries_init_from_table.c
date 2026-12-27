#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
#include "structs/menu.h"

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries[];
extern char g_page_planet_missions[];
extern MenuPageItem g_menu_entry_table[];
/* Retail rereads the list pointer at each search step. */
extern int * volatile g_map_id_list __attribute__((sda));
extern MapOverlay g_map_overlay_state;

/* Builds the menu entries from a table and puts the cursor on the entry matching the current selection. */
int menu_entries_init_from_table(MenuList *list)
{
    int i, entry;
    int *levels;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_entry_table[i].action = 3;
        g_menu_entry_table[i].page = g_page_planet_missions;
        g_menu_entry_table[i].text = g_menu_source_entries[g_visited_level_order[i]].name;
        g_menu_entry_table[i].subtext = g_menu_source_entries[g_visited_level_order[i]].subtext;
    }
    levels = g_map_id_list;
    g_menu_entry_table[i].text = 0;
    list->selected = 0;
    list->flags |= LIST_SCROLLS_AT_ONCE;
    for (i = 0, entry = levels[0]; entry; entry = g_map_id_list[++i]) {
        if (g_map_overlay_state.level == entry) {
            list->selected = i;
            break;
        }
    }
    return 0;
}
