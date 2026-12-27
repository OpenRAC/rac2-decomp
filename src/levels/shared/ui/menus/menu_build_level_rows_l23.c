#include "common.h"
#include "structs/menu_item.h"
/* Initialization-table relative of menu_build_level_rows_l00. The measured current
 * correction leaves the preceding function's tail in assembly. */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l23[];
extern char g_menu_init_callback_data[];
extern MenuPageItem g_menu_init_entries_l23[];
/* Reloaded at each search step in retail. */
extern int * volatile g_menu_select_list __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_menu_state_l23;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsObj2_2_;

/* Fills the menu entry table from the list of item ids, then finds which entry is currently selected and stores its index in the menu object. */
int menu_build_level_rows_l23(MenuBuildLevelRowsObj2_2_ *obj) {
    int i, current;
    int *select_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_init_entries_l23[i].action = LIST_OPENS_PAGE;
        g_menu_init_entries_l23[i].page = g_menu_init_callback_data;
        g_menu_init_entries_l23[i].text = g_menu_source_entries_l23[g_visited_level_order[i]].name;
        g_menu_init_entries_l23[i].subtext = g_menu_source_entries_l23[g_visited_level_order[i]].subtext;
    }
    select_list = g_menu_select_list;
    g_menu_init_entries_l23[i].text = 0;
    obj->unk_40 = 0;
    obj->unk_30 |= 0x8000;
    for (i = 0, current = select_list[0]; current; current = g_menu_select_list[++i]) {
        if (g_menu_state_l23.selected == current) {
            obj->unk_40 = i;
            break;
        }
    }
    return 0;
}
