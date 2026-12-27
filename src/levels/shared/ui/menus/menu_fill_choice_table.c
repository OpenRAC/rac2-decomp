#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Initialization-table relative of menu_fill_entries_from_item_list. The measured entry
 * correction leaves the preceding function's tail in assembly. */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l03[];
extern char g_menu_choice_callback[];
extern MenuPageItem g_menu_choice_entries[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l03 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l03;

/* Fills the menu choice table from the list of unlocked entries and puts the cursor on the one currently selected. */
int menu_fill_choice_table(char *menu) {
    int i, value;
    int *id_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_choice_entries[i].action = LIST_OPENS_PAGE;
        g_menu_choice_entries[i].page = g_menu_choice_callback;
        g_menu_choice_entries[i].text = g_menu_source_entries_l03[g_visited_level_order[i]].name;
        g_menu_choice_entries[i].subtext = g_menu_source_entries_l03[g_visited_level_order[i]].subtext;
    }
    id_list = g_map_id_list_l03;
    g_menu_choice_entries[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, value = id_list[0]; value; value = g_map_id_list_l03[++i]) {
        if (g_map_overlay_state_l03.level == value) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
