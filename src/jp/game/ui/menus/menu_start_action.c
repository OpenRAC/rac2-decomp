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
void menu_start_action_jp(MenuStartActionArgs *args)
{
  int result[4];

  result[0] = 0;
  menu_process_request_jp(args->unk_02, args->unk_04, result);
  return;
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
