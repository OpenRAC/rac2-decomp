#include "common.h"
#include "structs/menu_item.h"
/* Initialization-table relative of menu_fill_entries_from_item_list. The measured entry
 * correction leaves the preceding function's tail in assembly. */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l09[];
extern char g_menu_l09_entry_callback[];
extern MenuPageItem g_menu_l09_entry_list_2[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l09 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l09;

/* Fills the menu entry list from the saved item table and picks the entry that is currently selected. */
int menu_l09_build_entry_list(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l09_entry_list_2[i].action = LIST_OPENS_PAGE;
        g_menu_l09_entry_list_2[i].page = g_menu_l09_entry_callback;
        g_menu_l09_entry_list_2[i].text = g_menu_source_entries_l09[g_menu_entry_ids[i]].name;
        g_menu_l09_entry_list_2[i].subtext = g_menu_source_entries_l09[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l09;
    g_menu_l09_entry_list_2[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l09[++i]) {
        if (g_map_overlay_state_l09.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
