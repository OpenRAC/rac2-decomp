#include "common.h"
#include "structs/menu_item.h"

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l00[];
extern char g_menu_l00_entry_callback[];
extern MenuPageItem g_menu_l00_entry_table[];
extern int * volatile g_map_id_list_l00 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l00;

/* Fills the menu entry table from the entry ids and selects the entry matching the current
   choice (USA v2.00). Always returns 0. */
int menu_l16_fill_entries_from_item_list_us2(char *moby) {
    int i, menu_entry;
    int *items;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l00_entry_table[i].action = 3;
        g_menu_l00_entry_table[i].page = g_menu_l00_entry_callback;
        g_menu_l00_entry_table[i].text = g_menu_source_entries_l00[g_menu_entry_ids[i]].name;
        g_menu_l00_entry_table[i].subtext = g_menu_source_entries_l00[g_menu_entry_ids[i]].subtext;
    }
    items = g_map_id_list_l00;
    g_menu_l00_entry_table[i].text = 0;
    *(int *)(moby + 0x40) = 0;
    *(unsigned int *)(moby + 0x30) |= 0x8000;
    for (i = 0, menu_entry = items[0]; menu_entry; menu_entry = g_map_id_list_l00[++i]) {
        if (g_map_overlay_state_l00.selected == menu_entry) {
            *(int *)(moby + 0x40) = i;
            break;
        }
    }
    return 0;
}
