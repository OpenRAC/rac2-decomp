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
#include "structs/ui_kr.h"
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

/* A short-returning inline keeps retail's branch: the select happens in
   HImode, which has no movcc pattern, so jump.c cannot turn it into the
   xori/movz a promoted `short` local gets. */
static inline short pauseFlagState_r002D95D8(void) {
    if (g_hero.vehicle_mode != 1) {
        return 3;
    }
    return 0;
}

/* rac1-decomp src/game/pause.c: func_0021EDD8 */

extern int g_save_menu_screen __attribute__((sda));
extern LockUpdatePauseMenuState g_lock_update_pause_menu_state;
/* Updates the menu value from its owner and sets or clears the lock flag when certain buttons are held. */
int save_question_update_kr(void)
{
    if (g_save_menu_screen != SAVE_SCREEN_READY && g_save_menu_screen != SAVE_SCREEN_AUTO_SAVES) {
        g_lock_update_pause_menu_state.unk_018 = *(int *)(g_lock_update_pause_menu_state.object + 0xE0);
        return 0;
    }
    {
        unsigned int flags = g_pad_state.pressed_unmasked;
        if (flags & (PAD_CROSS | PAD_CIRCLE)) {
            g_lock_update_pause_menu_state.clear = 0;
            g_lock_update_pause_menu_state.unk_018 = *(int *)(g_lock_update_pause_menu_state.object + 0xE0);
            *(int *)(g_lock_update_pause_menu_state.object + 0x12C) = 1;
        } else if (flags & 0x10) {
            g_lock_update_pause_menu_state.unk_018 = *(int *)(g_lock_update_pause_menu_state.object + 0xE0);
            *(int *)(g_lock_update_pause_menu_state.object + 0x12C) = 0;
        }
    }
    return 0;
}

/* rac1-decomp src/game/pause.c: func_00222D70 */
