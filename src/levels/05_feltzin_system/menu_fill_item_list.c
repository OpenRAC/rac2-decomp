#include "common.h"
#include "structs/menu_item.h"
/* menu_fill_item_list is the level 5 copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x00367350, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 05:0029D4F0 points there.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_l05_source_entries[];
extern char g_menu_l05_item_callback[];
extern MenuPageItem g_menu_l05_item_list_2[];
/* Reloaded at each search step in retail. */
extern int * volatile g_menu_l05_item_list __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_menu_l05_state;

/* Fills the level's menu list from the global item list and sets the highlighted row to the currently selected item. */
int menu_fill_item_list(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l05_item_list_2[i].action = LIST_OPENS_PAGE;
        g_menu_l05_item_list_2[i].page = g_menu_l05_item_callback;
        g_menu_l05_item_list_2[i].text = g_menu_l05_source_entries[g_menu_entry_ids[i]].name;
        g_menu_l05_item_list_2[i].subtext = g_menu_l05_source_entries[g_menu_entry_ids[i]].subtext;
    }
    list = g_menu_l05_item_list;
    g_menu_l05_item_list_2[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_menu_l05_item_list[++i]) {
        if (g_menu_l05_state.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
