#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* menu_build_level_rows_l12 is the level 12 copy of menu_build_level_rows_l00 (menu_build_level_rows_l00.c), with the
 * level's own tables. Its catalogue entry starts at 0x0035A848, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 12:00288180 points there.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l12[];
extern char g_menu_list_callback[];
extern MenuPageItem g_menu_list_entries_2_l12[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l12 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l12;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMenu;

/* Fills the menu's list with one entry for each of up to 28 ids, ends the list with a zero id,
   and moves the cursor at menu+0x40 to the currently selected entry. Returns 0. */
int menu_build_level_rows_l12(MenuBuildLevelRowsMenu *menu) {
    int i, entry;
    int *entry_list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_list_entries_2_l12[i].action = LIST_OPENS_PAGE;
        g_menu_list_entries_2_l12[i].page = g_menu_list_callback;
        g_menu_list_entries_2_l12[i].text = g_menu_source_entries_l12[g_visited_level_order[i]].name;
        g_menu_list_entries_2_l12[i].subtext = g_menu_source_entries_l12[g_visited_level_order[i]].subtext;
    }
    entry_list = g_map_id_list_l12;
    g_menu_list_entries_2_l12[i].text = 0;
    menu->unk_40 = 0;
    menu->unk_30 |= 0x8000;
    for (i = 0, entry = entry_list[0]; entry; entry = g_map_id_list_l12[++i]) {
        if (g_map_overlay_state_l12.level == entry) {
            menu->unk_40 = i;
            break;
        }
    }
    return 0;
}
