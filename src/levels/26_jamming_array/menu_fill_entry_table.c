#include "common.h"
#include "structs/menu_item.h"
/* menu_fill_entry_table is level 26's copy of menu_fill_entries_from_item_list (menu_fill_entries_from_item_list.c), with the
 * level's own tables. Its catalogue entry starts at 0x003547E8, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 26:00286D80 points there.
 */

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_source_entries_l26[];
extern char g_menu_l26_entry_callback[];
extern MenuPageItem g_menu_l26_init_entries[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l26 __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_map_overlay_state_l26;

/* Fills the menu entry table from the list of unlocked items, then finds which one is currently
   selected and stores its position in the object. */
int menu_fill_entry_table(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l26_init_entries[i].action = LIST_OPENS_PAGE;
        g_menu_l26_init_entries[i].page = g_menu_l26_entry_callback;
        g_menu_l26_init_entries[i].text = g_menu_source_entries_l26[g_menu_entry_ids[i]].name;
        g_menu_l26_init_entries[i].subtext = g_menu_source_entries_l26[g_menu_entry_ids[i]].subtext;
    }
    list = g_map_id_list_l26;
    g_menu_l26_init_entries[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l26[++i]) {
        if (g_map_overlay_state_l26.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
