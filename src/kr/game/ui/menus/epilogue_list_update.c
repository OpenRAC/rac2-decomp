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

/* rac1-decomp src/game/pause.c: func_00222D70 */

/* Handles input for a list of 12 entries: close, back, and stepping forward or back with wrap-around. */
int epilogue_list_update_kr(MenuPagedLabel *epilogue)
{
    int flags;
    if (g_pad_state.pressed_unmasked & (PAD_START | PAD_SELECT)) {
        if (g_menu_system.close_locked == 0)
            return 1;
    }
    flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & (PAD_RIGHT | (PAD_CROSS | PAD_CIRCLE))) {
        epilogue->value = (epilogue->value + 1) % 12;
        snd_play_menu_sound_if_enabled(1, 17);
    } else if (flags & (PAD_LEFT | PAD_CIRCLE)) {
        epilogue->value = (epilogue->value + 11) % 12;
        snd_play_menu_sound_if_enabled(1, 17);
    }
    return 0;
}
