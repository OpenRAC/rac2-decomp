#include "common.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_level_l22_select_sources[];
extern char g_str_level_select_payload[];
extern MenuPageItem g_level_l22_select_rows[];
/* Reloaded at each search step in retail. */
extern int * volatile g_level_select_row_lists __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_menu_l22_state;

/* Fills in the rows of a level-select menu in level order and sets the menu to the currently chosen entry. */
int menu_l22_init_level_select_rows(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_level_l22_select_rows[i].action = LIST_OPENS_PAGE;
        g_level_l22_select_rows[i].page = g_str_level_select_payload;
        g_level_l22_select_rows[i].text = g_level_l22_select_sources[g_menu_entry_ids[i]].name;
        g_level_l22_select_rows[i].subtext = g_level_l22_select_sources[g_menu_entry_ids[i]].subtext;
    }
    list = g_level_select_row_lists;
    g_level_l22_select_rows[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_level_select_row_lists[++i]) {
        if (g_menu_l22_state.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
