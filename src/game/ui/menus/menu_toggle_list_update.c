#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

/* func_002DB1B0 in its own unit: its fade value and toggle flag are written through $gp, so the
   file is compiled at -G32 (config/cflags.txt). D_001B1F10 is read absolute and written through
   $gp, so it has a plain name and an sda name (as D_001A7478 in 002D01D0-g32.c). */
extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern float g_screen_fade __attribute__((sda));
extern unsigned char D_001B1F10_sda __attribute__((sda));
extern unsigned char g_render_flag_byte;
extern void snd_play_menu_sound_if_enabled(int, int);
extern int request_begin_slot(int, int, int, int, int);
extern void FadeToBlack(int);

/* Handles input for a list menu: moves the cursor, toggles the chosen entry, or starts a short fade for special entries. */
int menu_toggle_list_update(MenuOptionList *list)
{
    int active = g_menu_system.current->focus == &list->screen;
    int flags;
    int old;

    if (list->fade_timer != 0) {
        int t = --list->fade_timer;
        g_screen_fade = (float)(t < 5 ? t : 4) * 0.25f;
        return 0;
    }
    if (!active)
        return 0;
    {
        int *state = (int *)&g_pad_state;
        if (!(state[0x1C4 / 4] & 0x900))
            goto proceed;
        if (g_menu_system.close_locked == 0)
            return 1;
    }
proceed:
    {
        int *state = (int *)&g_pad_state;
        flags = state[0x1C4 / 4];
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
    if (g_pad_state.pressed_unmasked & PAD_CROSS) {
        snd_play_menu_sound_if_enabled(0, 0x11);

        if (list->list[list->selection].flags & 1) {
            if (D_001B1F10_sda) {
                request_begin_slot(4, 1, 3, (int)g_menu_system.current, 0);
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
