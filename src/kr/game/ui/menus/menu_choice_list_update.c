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

/* A row of a choice list: its label, the byte it edits and up to four choice labels. */
typedef struct {
    int text;
    unsigned char *value;
    int choices[4];
} ChoiceRow;

typedef struct {
    char pad00[0x34];
    ChoiceRow *rows;
    int selected;
} ChoiceMenu;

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

/* Choice list input: close, back, row navigation and cycling the selected row's value. */
int menu_choice_list_update_kr(ChoiceMenu *menu)
{
    int previous;

    if (g_menu_system.current->focus != menu)
        return 0;
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) != 0 && g_menu_system.close_locked == 0)
        return 1;
    if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) != 0) {
        return menu_go_back();
    }

    previous = menu->selected;
    if ((g_pad_state.pressed_unmasked & PAD_UP) != 0 && previous != 0)
        menu->selected = previous - 1;
    if ((g_pad_state.pressed_unmasked & PAD_DOWN) != 0) {
        int selected = menu->selected;

        if (menu->rows[selected + 1].text != 0)
            menu->selected = selected + 1;
    }
    if (previous != menu->selected)
        snd_play_menu_sound_if_enabled(1, 0x11);

    {
        ChoiceRow *row = &menu->rows[menu->selected];
        int *choices = row->choices;
        int count = 0;

        if (choices[0] != 0) {
            do {
                count++;
            } while (choices[count] != 0 && count < 4);
        }
        if ((g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) != 0) {
            unsigned char *value = row->value;

            if (value != 0) {
                *value = (*value + 1) % count;
                snd_play_menu_sound_if_enabled(0, 0x11);
            }
        }
    }
    return 0;
}

/* rac1-decomp src/game/pause.c: func_00222D70 */
