/*
 * More particles, the sampling of a path, and the pause menu: its state, its frame and the input
 * of its screens. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "structs/camera.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/path.h"
#include "structs/particles/fading_drift_alt.h"
#include "structs/particles/color_changing.h"
#include "structs/particles/growing_fading.h"
#include "structs/particles/falling_smoke.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/text.h"
#include "game/save.h"
#include "game/moby.h"
#include "globals/menu_flag_target.h"

extern UiState *g_ui[] __attribute__((sda));

#define COUNT_MAX 32000 /* where update_count stops */

extern int g_save_menu_flags __attribute__((sda));
extern int g_level_loop_count __attribute__((sda));
extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern void process_unlock_code_input_jp(void);
extern void menu_enter_pause_mode_two(void);
extern void menu_enter_pause_mode_three(void);
extern void menu_enter_pause_mode_four(void);
extern void menu_update_pause_widgets_jp(void);
extern void menu_handle_pause_fade_timer(void);
extern void menu_close_and_save_choices_jp(void);

/* Runs one frame of the pause menu and calls the handler for the state it is in. */
void menu_update_pause_jp(void)
{
    g_menu_system.update_count =
        (g_menu_system.update_count > COUNT_MAX - 1) ? COUNT_MAX : g_menu_system.update_count + 1;
    g_menu_system.redraws = 0;
    if (g_menu_system.select_cooldown) {
        --g_menu_system.select_cooldown;
    }
    if ((g_memcard_state.state < CARD_FORMAT) && (g_memcard_state.job < 0)) {
        ++g_menu_system.card_idle_frames;
    } else {
        g_menu_system.card_idle_frames = 0;
    }
    process_unlock_code_input_jp();
    if ((g_save_menu_flags & SAVE_FLAG_CARD_REMOVED) && (g_menu_system.state == MENU_IS_OPEN) && (g_level_loop_count >= 8)) {
        if (!game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)g_menu_system.current, 0)) {
            return;
        }
    }
    switch (g_menu_system.state) {
    case MENU_SETS_UP:
        menu_enter_pause_mode_two();
        break;
    case MENU_SETS_UP_2:
        menu_enter_pause_mode_three();
        break;
    case MENU_CHANGES_PAGE:
        menu_enter_pause_mode_four();
        break;
    case MENU_IS_OPEN:
        menu_update_pause_widgets_jp();
        break;
    case MENU_IS_CLOSING:
        menu_handle_pause_fade_timer();
        UpdateSoundVoices();
        g_hero.move_lock_timer = 10;
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    moby_update_visible_objects();
    UpdateSoundVoices();
    if (g_menu_system.close_request) {
        menu_close_and_save_choices_jp();
    }
}

#define TARGET_HIDDEN 4 /* MenuFlagTarget.flags (assumed) */

extern MenuGrid g_menu_cursor_object;
extern MenuFlagTarget *g_menu_flag_target;
extern int ui_update_gadget_screen_jp(int pressed, void *out);

/* Handles menu input and keeps the menu flags in step with the current selection. Returns 1 when Start or Select
   closes the menu, and -1 when Triangle does. */
int gadgets_page_update_jp(void)
{
    int scratch[4];
    int before = menu_get_setting_value();
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        /* KEPT: one variable for the page and the result, and a goto to one return, for the same branches. */
        int value = (int)g_menu_system.current->back;

        if (value != 0) {
            g_menu_system.next = (MenuPage *)value;
        } else if (g_menu_system.close_locked == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }

    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_gadget_screen_jp(pressed, scratch);
    }

    if (g_ui[0] != 0) {
        int after = menu_get_setting_value();

        if ((before == after) && (g_music_state.read_state == 0) &&
            (((g_menu_cursor_object.down == after) && (g_menu_cursor_object.cols == 2)) ||
             ((g_menu_cursor_object.left == after) && (g_menu_cursor_object.cols == 4)))) {
            g_menu_flag_target->flags &= ~TARGET_HIDDEN;
        } else {
            g_menu_flag_target->flags |= TARGET_HIDDEN;
        }
        g_menu_cursor_object.right = after;
    }
    return result;
}
