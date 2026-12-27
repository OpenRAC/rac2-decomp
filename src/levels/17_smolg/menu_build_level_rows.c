#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l17[];
extern char g_menu_row_payload_l17[];
extern MenuPageItem g_level_menu_rows_l17[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l17 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l17;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMenu2;

/* Fills the menu with one row for each id in the menu entry list (up to 28), ends the rows with
   a zero id and puts the cursor on the currently selected entry. Returns 0. */
int menu_build_level_rows_l17(MenuBuildLevelRowsMenu2 *menu) {
    int i, entry;
    int *row_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_level_menu_rows_l17[i].action = LIST_OPENS_PAGE;
        g_level_menu_rows_l17[i].page = g_menu_row_payload_l17;
        g_level_menu_rows_l17[i].text = g_menu_source_entries_l17[g_visited_level_order[i]].name;
        g_level_menu_rows_l17[i].subtext = g_menu_source_entries_l17[g_visited_level_order[i]].subtext;
    }
    row_list = g_map_id_list_l17;
    g_level_menu_rows_l17[i].text = 0;
    menu->unk_40 = 0;
    menu->unk_30 |= 0x8000;
    for (i = 0, entry = row_list[0]; entry; entry = g_map_id_list_l17[++i]) {
        if (g_map_overlay_state_l17.level == entry) {
            menu->unk_40 = i;
            break;
        }
    }
    return 0;
}
