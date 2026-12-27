#include "common.h"
#include "structs/menu_item.h"

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l08[];
extern char g_level_select_callback[];
extern MenuPageItem g_level_l08_select_rows[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l08 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l08;

/* Fills the level menu rows from the level order list and selects the row for the current level. */
int menu_l08_init_level_select_rows(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_level_l08_select_rows[i].action = LIST_OPENS_PAGE;
        g_level_l08_select_rows[i].page = g_level_select_callback;
        g_level_l08_select_rows[i].text = g_menu_source_entries_l08[g_menu_entry_ids[i]].name;
        g_level_l08_select_rows[i].subtext = g_menu_source_entries_l08[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l08;
    g_level_l08_select_rows[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l08[++i]) {
        if (g_map_overlay_state_l08.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
