#include "common.h"
#include "enums/save_screen.h"
#include "structs/map_overlay.h"
#include "structs/gs.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/music.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/page_preview.h"
#include "globals/is_pal_video.h"
#include "globals/lock_update_pause_menu_state.h"
#include "structs/disc_table.h"
#include "globals/subtitle_state.h"
#include "structs/text_window.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} MenuStartActionArgs;

/* Starts a menu action using the two values stored in the menu object. */
void menu_start_action_kr(MenuStartActionArgs *args)
{
  int result[4];

  result[0] = 0;
  menu_process_request_kr(args->unk_02, args->unk_04, result);
  return;
}

extern int menu_update_entry_states(int *);
extern int menu_list_active_entries_kr(unsigned int, unsigned int, unsigned int, int);
extern int g_selected_map_index;
extern PagePreview g_page_preview;
extern int g_level_page_entry_value[];

/* Sets up a preview of the selected entry by loading its two data words from the tables. */
int mission_list_enter_kr(int *object)
{
    menu_update_entry_states(object);
    *(int *)((char *)object + 0xA0) = menu_list_active_entries_kr(0x70000000, 0, 0x70000100, 1);
    {
        char *base = (char *)object + 0x30;
        int index = g_selected_map_index;

        if (*(int *)(base + (index << 2)) != -1) {
            g_page_preview.timer = -0x240;
            g_page_preview.item = *(int *)(0x70000000 + 4 * *(int *)(base + (index << 2)));
            *(int *)g_level_page_entry_value = *(int *)(0x70000100 + 4 * *(int *)(base + (index << 2)));
        }
    }
    object[41] = 0;
    return 0;
}

/* A short-returning inline keeps retail's branch: the select happens in
   HImode, which has no movcc pattern, so jump.c cannot turn it into the
   xori/movz a promoted `short` local gets. */
static inline short pauseFlagState_r002D95D8(void) {
    if (g_hero.vehicle_mode != 1) {
        return 3;
    }
    return 0;
}
