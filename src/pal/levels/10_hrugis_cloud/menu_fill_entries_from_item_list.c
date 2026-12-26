#include "common.h"
#include "structs/menu_item.h"

extern int g_menu_entry_ids[];
extern LevelMenuText g_menu_l00_source_entries[];
extern char g_menu_l00_entry_callback[];
extern MenuPageItem g_menu_l00_entry_table[];
extern int * volatile g_menu_l00_item_list __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_format_root;

/* Fills the menu entry table from the list of entry ids and selects the entry that matches the current value (PAL copy of menu_fill_entries_from_item_list). */
int menu_fill_entries_from_item_list_pal(char *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_menu_l00_entry_table[i].action = 3;
        g_menu_l00_entry_table[i].page = g_menu_l00_entry_callback;
        g_menu_l00_entry_table[i].text = g_menu_l00_source_entries[g_menu_entry_ids[i]].name;
        g_menu_l00_entry_table[i].subtext = g_menu_l00_source_entries[g_menu_entry_ids[i]].subtext;
    }
    list = g_menu_l00_item_list;
    g_menu_l00_entry_table[i].text = 0;
    *(int *)(obj + 0x40) = 0;
    *(unsigned int *)(obj + 0x30) |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_menu_l00_item_list[++i]) {
        if (g_format_root.selected == entry) {
            *(int *)(obj + 0x40) = i;
            break;
        }
    }
    return 0;
}
