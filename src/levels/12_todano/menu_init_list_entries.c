#include "common.h"
#include "structs/menu_item.h"
/* menu_init_list_entries is the level 12 copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x0035A848, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 12:00288180 points there.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l12[];
extern char g_menu_list_callback[];
extern MenuPageItem g_menu_l12_list_entries_2[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l12 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l12;

/* Fills the menu's list with one entry for each of up to 28 ids, ends the list with a zero id,
   and moves the cursor at menu+0x40 to the currently selected entry. Returns 0. */
int menu_init_list_entries(char *menu) {
    int i, entry;
    int *entry_list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l12_list_entries_2[i].action = LIST_OPENS_PAGE;
        g_menu_l12_list_entries_2[i].page = g_menu_list_callback;
        g_menu_l12_list_entries_2[i].text = g_menu_source_entries_l12[g_menu_entry_ids[i]].name;
        g_menu_l12_list_entries_2[i].subtext = g_menu_source_entries_l12[g_menu_entry_ids[i]].subtext;
    }
    entry_list = g_map_id_list_l12;
    g_menu_l12_list_entries_2[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = entry_list[0]; entry; entry = g_map_id_list_l12[++i]) {
        if (g_map_overlay_state_l12.selected == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
