#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"
/* menu_build_level_rows_l26 is level 26's copy of menu_build_level_rows_l00 (menu_build_level_rows_l00.c), with the
 * level's own tables. Its catalogue entry starts at 0x003547E8, after the previous body's
 * 16-byte tail (FUNCTION_ENTRY_OFFSETS); the word at 26:00286D80 points there.
 */

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l26[];
extern char g_level_row_payload_l26[];
extern MenuPageItem g_level_menu_rows_l26[];
/* Reloaded at each search step in retail. */
extern int * volatile g_map_id_list_l26 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l26;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsObj2;

/* Fills the menu entry table from the list of unlocked items, then finds which one is currently
   selected and stores its position in the object. */
int menu_build_level_rows_l26(MenuBuildLevelRowsObj2 *obj) {
    int i, entry;
    int *list;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_level_menu_rows_l26[i].action = LIST_OPENS_PAGE;
        g_level_menu_rows_l26[i].page = g_level_row_payload_l26;
        g_level_menu_rows_l26[i].text = g_menu_source_entries_l26[g_visited_level_order[i]].name;
        g_level_menu_rows_l26[i].subtext = g_menu_source_entries_l26[g_visited_level_order[i]].subtext;
    }
    list = g_map_id_list_l26;
    g_level_menu_rows_l26[i].text = 0;
    obj->unk_40 = 0;
    obj->unk_30 |= 0x8000;
    for (i = 0, entry = list[0]; entry; entry = g_map_id_list_l26[++i]) {
        if (g_map_overlay_state_l26.level == entry) {
            obj->unk_40 = i;
            break;
        }
    }
    return 0;
}
