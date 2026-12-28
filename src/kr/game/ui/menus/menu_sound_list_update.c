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

/* A menu page: the page the back button opens and the menu taking input. */
typedef struct {
    char pad00[0xE0];
    int back;
    char padE4[4];
    void *focus;
    char padEC[0x128 - 0xEC];
    int pendingFocus;
} LocalMenuPage;

typedef struct {
    char pad00[0x30];
    unsigned int flags;
    char pad34[0xC];
    int selection;
} Menu;
extern IsPalVideo g_is_pal_video __attribute__((sda));
extern int *g_map_id_list __attribute__((sda));

/* Sound menu input: back and close, row navigation, volume sliders and the mode toggle. */
int menu_sound_list_update_kr(Menu *menu)
{
    int previous;
    int old_slider1;
    int old_slider0;

    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) != 0 && g_menu_system.close_locked == 0)
        return 1;
    if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) != 0) {
        return menu_go_back();
    }

    previous = menu->selection;
    if ((g_pad_state.pressed_unmasked & PAD_UP) != 0)
        menu->selection = (previous + 2) % 3;
    if ((g_pad_state.pressed_unmasked & PAD_DOWN) != 0)
        menu->selection = (menu->selection + 1) % 3;
    if (menu->selection != previous || ((LocalMenuPage *)g_menu_system.current)->pendingFocus != 0) {
        snd_play_menu_sound_if_enabled(1, 0x11);
        if (menu->flags & 0x20)
            map_set_current_and_refresh(g_map_id_list[menu->selection]);
    }

    old_slider1 = g_is_pal_video.slider1;
    old_slider0 = g_is_pal_video.slider0;
    if ((g_pad_state.held_unmasked & PAD_RIGHT) != 0) {
        if (menu->selection == 0) {
            int next = g_is_pal_video.slider0 + 3;
            g_is_pal_video.slider0 = next < 1025 ? next : 1024;
        }
        if (menu->selection == 1) {
            int next = g_is_pal_video.slider1 + 3;
            g_is_pal_video.slider1 = next < 1025 ? next : 1024;
        }
    }
    if ((g_pad_state.held_unmasked & PAD_LEFT) != 0) {
        if (menu->selection == 0) {
            int next = g_is_pal_video.slider0 - 3;
            g_is_pal_video.slider0 = next >= 0 ? next : 0;
        }
        if (menu->selection == 1) {
            int next = g_is_pal_video.slider1 - 3;
            g_is_pal_video.slider1 = next >= 0 ? next : 0;
        }
    }
    if (old_slider1 != g_is_pal_video.slider1 || old_slider0 != g_is_pal_video.slider0)
        snd_set_default_group_volumes();

    if ((g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) != 0) {
        if (menu->selection == 2)
            g_is_pal_video.mode = !g_is_pal_video.mode;
        snd_SetPlaybackMode(!g_is_pal_video.mode);
        snd_play_menu_sound_if_enabled(0, 0x11);
    }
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

/* rac1-decomp src/game/pause.c: func_0021EDD8 */

/* rac1-decomp src/game/pause.c: func_00222D70 */
