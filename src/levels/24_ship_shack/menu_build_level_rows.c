#include "common.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l24[];
extern char g_menu_entry_payload[];
extern MenuPageItem g_menu_init_entries_l24[];
/* Reloaded at each search step in retail. */
extern int * volatile g_owner_entry_list __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_menu_state_l24;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMenu2_;

/* Fills the menu rows from the level list and selects the entry that matches the current owner. */
int menu_build_level_rows_l24(MenuBuildLevelRowsMenu2_ *menu) {
    int i, current_entry;
    int *owner_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_init_entries_l24[i].action = LIST_OPENS_PAGE;
        g_menu_init_entries_l24[i].page = g_menu_entry_payload;
        g_menu_init_entries_l24[i].text = g_menu_source_entries_l24[g_visited_level_order[i]].name;
        g_menu_init_entries_l24[i].subtext = g_menu_source_entries_l24[g_visited_level_order[i]].subtext;
    }
    owner_list = g_owner_entry_list;
    g_menu_init_entries_l24[i].text = 0;
    menu->unk_40 = 0;
    menu->unk_30 |= 0x8000;
    for (i = 0, current_entry = owner_list[0]; current_entry; current_entry = g_owner_entry_list[++i]) {
        if (g_menu_state_l24.selected == current_entry) {
            menu->unk_40 = i;
            break;
        }
    }
    return 0;
}
