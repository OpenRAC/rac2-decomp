#include "common.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_level_select_sources_l22[];
extern char g_str_level_select_payload[];
extern MenuPageItem g_level_select_rows_l22[];
/* Reloaded at each search step in retail. */
extern int * volatile g_level_select_row_lists __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_menu_state_l22;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsObj;

/* Fills in the rows of a level-select menu in level order and sets the menu to the currently chosen entry. */
int menu_build_level_rows_l22(MenuBuildLevelRowsObj *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_level_select_rows_l22[i].action = LIST_OPENS_PAGE;
        g_level_select_rows_l22[i].page = g_str_level_select_payload;
        g_level_select_rows_l22[i].text = g_level_select_sources_l22[g_visited_level_order[i]].name;
        g_level_select_rows_l22[i].subtext = g_level_select_sources_l22[g_visited_level_order[i]].subtext;
    }
    list = g_level_select_row_lists;
    g_level_select_rows_l22[i].text = 0;
    obj->unk_40 = 0;
    obj->unk_30 |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_level_select_row_lists[++i]) {
        if (g_menu_state_l22.selected == entry) {
            obj->unk_40 = i;
            break;
        }
    }
    return 0;
}
