#include "common.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/save.h"

typedef struct { int f0; unsigned char *toggle; int pad8[2]; int flags; } ListEntry;
typedef struct { char pad0[0x34]; ListEntry *list; int cursor; int timer; } ListMenu;
extern MenuSystem g_menu_system;
extern float g_black_fade __attribute__((sda));
extern unsigned char D_001B1F10_sda __attribute__((sda));
extern unsigned char g_render_flag_byte;

/* Toggle list input: counts down the fade, handles close and back, moves the cursor and flips the selected entry's switch or starts the action. */
int menu_toggle_list_update_pal(ListMenu *object)
{
    MenuSystem *root = &g_menu_system;
    int active = *(ListMenu **)((char *)root->current + 0xE8) == object;
    int flags;
    int old;

    if (object->timer != 0) {
        int timer_left = --object->timer;
        g_black_fade = (float)(timer_left < 5 ? timer_left : 4) * 0.25f;
        return 0;
    }
    if (!active)
        return 0;
    {
        PadState *state = &g_pad_state;
        if ((int)state->pressed_unmasked & 0x900) {
            if (root->close_locked == 0)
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
    old = object->cursor;
    if (flags & 0x1000) {
        if (old != 0)
            object->cursor = old - 1;
    }
    if (g_pad_state.pressed_unmasked & PAD_DOWN) {
        int cursor_now = object->cursor;
        if (object->list[cursor_now + 1].f0 != 0)
            object->cursor = cursor_now + 1;
    }
    if (g_pad_state.pressed_unmasked & PAD_CROSS) {
        snd_play_menu_sound_if_enabled(0, 0x11);

        if (object->list[object->cursor].flags & 1) {
            if (D_001B1F10_sda) {
                game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, 3, (int)g_menu_system.current, 0);
            } else {
                FadeToBlack(4);
                object->timer = 0xD;
                D_001B1F10_sda = !g_render_flag_byte;
            }
        } else if (object->list[object->cursor].toggle) {
            *object->list[object->cursor].toggle = !*object->list[object->cursor].toggle;
        }
    }
    if (object->cursor != old)
        snd_play_menu_sound_if_enabled(1, 0x11);
    return 0;
}
