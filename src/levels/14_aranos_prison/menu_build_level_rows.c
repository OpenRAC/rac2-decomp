#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* menu_build_level_rows_l14 is the level 14 copy of menu_build_level_rows_l00 (menu_build_level_rows_l00.c), with the
 * level's own tables. Its catalogue entry starts at 0x0035F520, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 14:0028D180 points there.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l14[];
extern char g_menu_item_payload_l14[];
extern MenuPageItem g_menu_selection_entries[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l14 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l14;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMenu;

/* Fills the menu entry list from the table of unlocked ids, then finds which entry is currently selected and stores its index. */
int menu_build_level_rows_l14(MenuBuildLevelRowsMenu *menu) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_menu_selection_entries[i].action = LIST_OPENS_PAGE;
        g_menu_selection_entries[i].page = g_menu_item_payload_l14;
        g_menu_selection_entries[i].text = g_menu_source_entries_l14[g_visited_level_order[i]].name;
        g_menu_selection_entries[i].subtext = g_menu_source_entries_l14[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l14;
    g_menu_selection_entries[i].text = 0;
    menu->unk_40 = 0;
    menu->unk_30 |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l14[++i]) {
        if (g_map_overlay_state_l14.level == entry) {
            menu->unk_40 = i;
            break;
        }
    }
    return 0;
}
