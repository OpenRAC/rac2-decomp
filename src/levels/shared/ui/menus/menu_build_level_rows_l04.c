#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l04[];
extern char g_menu_entry_callback_l04[];
extern MenuPageItem g_menu_entry_list_l04[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l04 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l04;

/* Fills the menu entry list from the level tables and selects the entry that is current. */
int menu_build_level_rows_l04(char *menu) {
    int i, entry;
    int *id_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_entry_list_l04[i].action = 3;
        g_menu_entry_list_l04[i].page = g_menu_entry_callback_l04;
        g_menu_entry_list_l04[i].text = g_menu_source_entries_l04[g_visited_level_order[i]].name;
        g_menu_entry_list_l04[i].subtext = g_menu_source_entries_l04[g_visited_level_order[i]].subtext;
    }
    id_list = g_map_id_list_l04;
    g_menu_entry_list_l04[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = id_list[0]; entry; entry = g_map_id_list_l04[++i]) {
        if (g_map_overlay_state_l04.level == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
