#include "common.h"
#include "structs/menu_item.h"
/* menu_fill_selection_entries is the level 14 copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x0035F520, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 14:0028D180 points there.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l14[];
extern char g_menu_entry_callback_l14[];
extern MenuPageItem g_menu_selection_entries[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l14 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l14;

/* Fills the menu entry list from the table of unlocked ids, then finds which entry is currently selected and stores its index. */
int menu_fill_selection_entries(char *menu) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_selection_entries[i].action = LIST_OPENS_PAGE;
        g_menu_selection_entries[i].page = g_menu_entry_callback_l14;
        g_menu_selection_entries[i].text = g_menu_source_entries_l14[g_menu_entry_ids[i]].name;
        g_menu_selection_entries[i].subtext = g_menu_source_entries_l14[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l14;
    g_menu_selection_entries[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l14[++i]) {
        if (g_map_overlay_state_l14.selected == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
