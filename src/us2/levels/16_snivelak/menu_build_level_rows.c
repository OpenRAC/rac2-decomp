#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu_item.h"

extern int g_visited_level_order[];
extern LevelMenuText g_menu_source_entries_l00[];
extern char g_level_row_payload_l00[];
extern MenuPageItem g_level_menu_rows_l00[];
extern int * volatile g_map_id_list_l00 __attribute__((sda));
extern MapOverlay g_map_overlay_state_l00;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 unk_40;
} MenuBuildLevelRowsMoby;

/* Fills the menu entry table from the entry ids and selects the entry matching the current
   choice (USA v2.00). Always returns 0. */
int menu_build_level_rows_l16_us2(MenuBuildLevelRowsMoby *moby) {
    int i, menu_entry;
    int *items;
    for (i = 0; i < 28 && g_visited_level_order[i]; i++) {
        g_level_menu_rows_l00[i].action = 3;
        g_level_menu_rows_l00[i].page = g_level_row_payload_l00;
        g_level_menu_rows_l00[i].text = g_menu_source_entries_l00[g_visited_level_order[i]].name;
        g_level_menu_rows_l00[i].subtext = g_menu_source_entries_l00[g_visited_level_order[i]].subtext;
    }
    items = g_map_id_list_l00;
    g_level_menu_rows_l00[i].text = 0;
    moby->unk_40 = 0;
    moby->unk_30 |= 0x8000;
    for (i = 0, menu_entry = items[0]; menu_entry; menu_entry = g_map_id_list_l00[++i]) {
        if (g_map_overlay_state_l00.level == menu_entry) {
            moby->unk_40 = i;
            break;
        }
    }
    return 0;
}
