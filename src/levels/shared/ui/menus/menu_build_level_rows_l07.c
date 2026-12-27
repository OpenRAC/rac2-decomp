#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l07[];
extern char g_level_row_payload_l07[];
extern MenuPageItem g_level_menu_rows_l07[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l07 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l07;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsObj2_;

/* Fills the level menu rows from the level order list and selects the row for the current level. */
int menu_build_level_rows_l07(MenuBuildLevelRowsObj2_ *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_level_menu_rows_l07[i].action = LIST_OPENS_PAGE;
        g_level_menu_rows_l07[i].page = g_level_row_payload_l07;
        g_level_menu_rows_l07[i].text = g_menu_source_entries_l07[g_visited_level_order[i]].name;
        g_level_menu_rows_l07[i].subtext = g_menu_source_entries_l07[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l07;
    g_level_menu_rows_l07[i].text = 0;
    obj->unk_40 = 0;
    obj->unk_30 |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l07[++i]) {
        if (g_map_overlay_state_l07.level == entry) {
            obj->unk_40 = i;
            break;
        }
    }
    return 0;
}
