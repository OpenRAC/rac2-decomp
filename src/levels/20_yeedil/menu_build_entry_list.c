#include "common.h"
#include "structs/menu_item.h"
/* menu_l20_build_entry_list is the level 20 copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x0036AE78, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 20:00292390 points there.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_l20_source_entries[];
extern char g_menu_l20_entry_callback[];
extern MenuPageItem g_menu_l20_entry_list_2[];
/* Reloaded at each search step in retail. */
extern int * volatile g_menu_l20_entry_list __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_menu_l20_state;

/* Fills the menu entry list from a table of ids, then finds which entry is currently picked and stores its position in the menu. */
int menu_l20_build_entry_list(char *menu) {
    int i, item;
    int *item_list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l20_entry_list_2[i].action = LIST_OPENS_PAGE;
        g_menu_l20_entry_list_2[i].page = g_menu_l20_entry_callback;
        g_menu_l20_entry_list_2[i].text = g_menu_l20_source_entries[g_menu_entry_ids[i]].name;
        g_menu_l20_entry_list_2[i].subtext = g_menu_l20_source_entries[g_menu_entry_ids[i]].subtext;
    }
    item_list = g_menu_l20_entry_list;
    g_menu_l20_entry_list_2[i].text = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, item = item_list[0]; item; item = g_menu_l20_entry_list[++i]) {
        if (g_menu_l20_state.selected == item) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
