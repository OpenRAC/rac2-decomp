#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l11[];
extern char g_menu_item_payload[];
extern MenuPageItem g_menu_selection_entries_l11[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l11 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l11;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMenu2;

/* Fills in the menu rows for the entries the player has, then selects the entry that is
   currently chosen. */
int menu_build_level_rows_l11(MenuBuildLevelRowsMenu2 *menu) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_selection_entries_l11[i].action = LIST_OPENS_PAGE;
        g_menu_selection_entries_l11[i].page = g_menu_item_payload;
        g_menu_selection_entries_l11[i].text = g_menu_source_entries_l11[g_visited_level_order[i]].name;
        g_menu_selection_entries_l11[i].subtext = g_menu_source_entries_l11[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l11;
    g_menu_selection_entries_l11[i].text = 0;
    menu->unk_40 = 0;
    menu->unk_30 |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l11[++i]) {
        if (g_map_overlay_state_l11.level == entry) {
            menu->unk_40 = i;
            break;
        }
    }
    return 0;
}
