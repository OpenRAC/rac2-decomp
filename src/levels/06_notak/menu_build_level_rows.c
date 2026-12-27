#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l06[];
extern char g_menu_row_payload_l06[];
extern MenuPageItem g_menu_row_table_l06[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l06 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l06;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMenu;

/* Fills the menu's row table with one row per listed level (at most 28, ending at the first zero
   id), ends it with a zero id, and selects the row of the currently chosen level. Returns 0. */
int menu_build_level_rows_l06(MenuBuildLevelRowsMenu *menu) {
    int i, entry;
    int *level_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_row_table_l06[i].action = LIST_OPENS_PAGE;
        g_menu_row_table_l06[i].page = g_menu_row_payload_l06;
        g_menu_row_table_l06[i].text = g_menu_source_entries_l06[g_visited_level_order[i]].name;
        g_menu_row_table_l06[i].subtext = g_menu_source_entries_l06[g_visited_level_order[i]].subtext;
    }
    level_list = g_map_id_list_l06;
    g_menu_row_table_l06[i].text = 0;
    menu->unk_40 = 0;
    menu->unk_30 |= 0x8000;
    for (i = 0, entry = level_list[0]; entry; entry = g_map_id_list_l06[++i]) {
        if (g_map_overlay_state_l06.level == entry) {
            menu->unk_40 = i;
            break;
        }
    }
    return 0;
}
