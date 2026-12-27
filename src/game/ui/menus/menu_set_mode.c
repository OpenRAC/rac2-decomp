#include "common.h"
#include "enums/message_mode.h"
#include "structs/memcard.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* -G8 sibling for src/game/ui/menus/menu_get_saved_state.c: menu_set_mode stores through $gp into the
   small-data word g_menu_mode, which only comes out gp-relative in a file built
   with -G8. */

typedef struct {
    char reserved00[0x40];
    s32 mode;
    char reserved44[0x10];
    s32 modeArg;
    s32 field58;
    s32 field5C[4];
    s32 field6C[4];
    s16 field7C;
    s16 field7E;
    s32 field80;
    char reserved84[4];
    s32 field88;
} Limits;

extern Limits g_modal_state;
extern s32 g_current_game_mode;
extern s32 g_menu_mode __attribute__((sda));

/* Switches the menu to a new mode. It clears the menu counters, plays the menu sound and may start a pause. */
void menu_set_mode(s32 newMode, s32 modeArg)
{
    s32 i;

    g_menu_mode = newMode;
    if (newMode == MESSAGE_SAVE_FAILED) {
        g_modal_state.field80 = g_memcard_state.save_requests;
    } else {
        g_modal_state.field80 = 0;
    }
    g_modal_state.modeArg = modeArg;
    g_modal_state.mode = newMode;
    g_modal_state.field7C = 0;
    g_modal_state.field7E = 0;
    g_modal_state.field58 = 0;
    g_modal_state.field88 = (game_mode_get_last() != 3);
    if (g_current_game_mode != GAME_MODE_MENU) {
        snd_PauseAllSoundsInGroup(0x5D);
        if (menu_is_state_seven() == 0) {
            music_Pause(0);
        }
    }
    for (i = 0; i < 4; i++) {
        g_modal_state.field5C[i] = 0;
        g_modal_state.field6C[i] = 0;
    }
    if (newMode == MESSAGE_NOTICE) {
        snd_play_from_global_bank(0x12, 0, 0);
    }
}
