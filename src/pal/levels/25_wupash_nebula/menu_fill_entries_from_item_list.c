#include "common.h"
#include "structs/menu_item.h"

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l00[];
extern char g_menu_l00_entry_callback[];
extern MenuPageItem g_menu_l00_entry_table[];
extern int * volatile g_map_id_list_l00 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l00;

/* Fills the menu entry table from the list of menu ids, then selects the entry of the item list that matches the current selection. */
int menu_l25_fill_entries_from_item_list_pal(char *menu) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l00_entry_table[i].action = 3;
        g_menu_l00_entry_table[i].page = g_menu_l00_entry_callback;
        g_menu_l00_entry_table[i].text = g_menu_source_entries_l00[g_menu_entry_ids[i]].name;
        g_menu_l00_entry_table[i].subtext = g_menu_source_entries_l00[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l00;
    g_menu_l00_entry_table[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l00[++i]) {
        if (g_map_overlay_state_l00.selected == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
