#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* menu_build_entry_list_l20 is the level 20 copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x0036AE78, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 20:00292390 points there.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l20[];
extern char g_menu_entry_callback_l20[];
extern MenuPageItem g_menu_entry_list_2_l20[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l20 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l20;

/* Fills the menu entry list from a table of ids, then finds which entry is currently picked and stores its position in the menu. */
int menu_build_entry_list_l20(char *menu) {
    int i, item;
    int *item_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_entry_list_2_l20[i].action = LIST_OPENS_PAGE;
        g_menu_entry_list_2_l20[i].page = g_menu_entry_callback_l20;
        g_menu_entry_list_2_l20[i].text = g_menu_source_entries_l20[g_visited_level_order[i]].name;
        g_menu_entry_list_2_l20[i].subtext = g_menu_source_entries_l20[g_visited_level_order[i]].subtext;
    }
    item_list = g_map_id_list_l20;
    g_menu_entry_list_2_l20[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, item = item_list[0]; item; item = g_map_id_list_l20[++i]) {
        if (g_map_overlay_state_l20.level == item) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
