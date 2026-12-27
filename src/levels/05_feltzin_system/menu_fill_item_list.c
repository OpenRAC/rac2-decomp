#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* menu_fill_item_list is the level 5 copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x00367350, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 05:0029D4F0 points there.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l05[];
extern char g_menu_item_callback_l05[];
extern MenuPageItem g_menu_item_list_2_l05[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l05 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l05;

/* Fills the level's menu list from the global item list and sets the highlighted row to the currently selected item. */
int menu_fill_item_list(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_item_list_2_l05[i].action = LIST_OPENS_PAGE;
        g_menu_item_list_2_l05[i].page = g_menu_item_callback_l05;
        g_menu_item_list_2_l05[i].text = g_menu_source_entries_l05[g_visited_level_order[i]].name;
        g_menu_item_list_2_l05[i].subtext = g_menu_source_entries_l05[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l05;
    g_menu_item_list_2_l05[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l05[++i]) {
        if (g_map_overlay_state_l05.level == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
