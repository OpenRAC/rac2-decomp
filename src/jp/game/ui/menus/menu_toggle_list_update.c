#include "common.h"
#include "enums/message_mode.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/save.h"

/* menu_toggle_list_update_jp in its own unit: its fade value and toggle flag are written through $gp, so the
   file is compiled at -G32 (config/cflags.txt). g_render_flag_byte is read absolute and written through
   $gp, so it has a plain name and an sda name (as g_loader_state_word in menu_handle_extras_page_input.c). */
extern MenuSystem g_menu_system;
extern float g_black_fade __attribute__((sda));
extern unsigned char D_001B1F10_sda __attribute__((sda));
extern unsigned char g_render_flag_byte;

/* Handles input for a list menu: moves the cursor, toggles the chosen entry, or starts a short fade for special entries. */
int menu_toggle_list_update_jp(MenuOptionList *list)
{
    int active = g_menu_system.current->focus == &list->screen;
    int flags;
    int old;

    if (list->fade_timer != 0) {
        int t = --list->fade_timer;
        g_black_fade = (float)(t < 5 ? t : 4) * 0.25f;
        return 0;
    }
    if (!active)
        return 0;
    {
        PadState *state = &g_pad_state;
        if ((int)state->pressed_unmasked & 0x900) {
            if (g_menu_system.close_locked == 0)
                return 1;
        }
    }
    {
        PadState *state = &g_pad_state;
        flags = state->pressed_unmasked;
    }
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    old = list->selection;
    if (flags & PAD_UP) {
        if (old != 0)
            list->selection = old - 1;
    }
    if (g_pad_state.pressed_unmasked & PAD_DOWN) {
        int cur = list->selection;
        if (list->list[cur + 1].text != 0)
            list->selection = cur + 1;
    }
    if (g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) {
        snd_play_menu_sound_if_enabled(0, 0x11);

        if (list->list[list->selection].flags & 1) {
            if (D_001B1F10_sda) {
                game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_60HZ, (int)g_menu_system.current, 0);
            } else {
                FadeToBlack(4);
                list->fade_timer = 0x10;
                D_001B1F10_sda = !g_render_flag_byte;
            }
        } else if (list->list[list->selection].flag) {
            *list->list[list->selection].flag = !*list->list[list->selection].flag;
        }
    }
    if (list->selection != old)
        snd_play_menu_sound_if_enabled(1, 0x11);
    return 0;
}
