#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "structs/map_overlay.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/save.h"
#include "game/audio.h"

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls SetupGifPaging(0)
 *   - Calls ui_draw_choice_list()
 *   - Calls DoGifPaging()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

void SetupGifPaging(long);

void DoGifPaging(void);

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

extern void ui_draw_popup_kr(void);

/* Draws a menu page between the start and end of screen drawing. */
long long card_prompts_draw_kr(void)
{
    SetupGifPaging(0);
    ui_draw_popup_kr();
    DoGifPaging();
    return 0;
}

extern void ui_draw_small_list_menu_kr(void);

/* Draws a second kind of menu page between the start and end of screen drawing. */
int title_page_draw_kr(void) {
    SetupGifPaging(0);
    ui_draw_small_list_menu_kr();
    DoGifPaging();
    return 0;
}

extern MenuSystem g_menu_system;

extern void ui_draw_list_menu_kr(void);

/* Draws a third kind of menu page between the start and end of screen drawing. */
int title_options_page_draw_kr(void) {
    SetupGifPaging(0);
    ui_draw_list_menu_kr();
    DoGifPaging();
    return 0;
}

extern int ui_update_map_screen_kr(int);

/* Draws a menu page using the current button state. */
int planets_map_update_kr(void) {
    ui_update_map_screen_kr(g_pad_state.pressed_unmasked);
    return 0;
}

extern void ui_draw_map_screen_kr(void);

/* Draws a fourth kind of menu page between the start and end of screen drawing. */
int planets_map_draw_kr(void) {
    SetupGifPaging(0);
    ui_draw_map_screen_kr();
    DoGifPaging();
    return 0;
}

extern int g_current_map_index __attribute__((sda));
extern volatile unsigned char g_mission_active_flag __attribute__((sda));
extern int g_selected_map_index;
extern MapOverlay g_map_overlay_state;
extern void menu_set_pause_scale_inverse(float);
extern int ui_update_planet_screen(int);

/* Reads the buttons on the page-select menu: cancel closes, confirm picks the highlighted page and plays a sound or starts the change. */
int planet_info_update_kr(void)
{
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        FadeToBlack(4);
        menu_set_pause_scale_inverse(4.0f);
        result = menu_go_back();
    } else if (flags & 0xD00) {
        result = 1;
        g_selected_map_index = g_current_map_index;
    } else if (flags & 0x40) {
        MapOverlay *base = &g_map_overlay_state;
        if (g_current_map_index != base->level) {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            if (base->level != 0 && g_mission_active_flag == 0 && base->level == 2) {
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 1, 0x19, 0);
            } else if (level_is_mode_in_set() && level_run_mode_update_zero()) {
                level_leave_for(g_map_overlay_state.level, 1);
            } else {
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 1, g_map_overlay_state.level, 0);
            }
        } else {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            FadeToBlack(4);
        }
    } else {
        ui_update_planet_screen(flags);
    }
finish:
    return result;
}

int planet_info_update_l00_kr(void)
{
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        FadeToBlack(4);
        menu_set_pause_scale_inverse(4.0f);
        result = menu_go_back();
    } else if (flags & 0xD00) {
        result = 1;
        g_selected_map_index = g_current_map_index;
    } else if (flags & 0x40) {
        MapOverlay *base = &g_map_overlay_state;
        if (g_current_map_index != base->level) {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            if (base->level != 0 && g_mission_active_flag == 0 && base->level == 2) {
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 1, 0x19, 0);
            } else if (level_is_mode_in_set() && level_run_mode_update_zero()) {
                level_leave_for(g_map_overlay_state.level, 1);
            } else {
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 1, g_map_overlay_state.level, 0);
            }
        } else {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            FadeToBlack(4);
        }
    } else {
        ui_update_planet_screen(flags);
    }
finish:
    return result;
}

extern void ui_draw_planet_screen_kr(void);

/* Draws a fifth kind of menu page between the start and end of screen drawing. */
int planet_info_draw_kr(void) {
    SetupGifPaging(0);
    ui_draw_planet_screen_kr();
    DoGifPaging();
    return 0;
}

extern int menu_process_request_kr(int, int, int *);

extern int g_save_menu_flags __attribute__((sda));
extern char g_language __attribute__((sda));
extern int g_map_targets[];
extern void menu_clear_confirm_pending(void);
extern void menu_set_size_limits_kr(int, int);

/* Handles a request by type (0 and 1 do nothing): the others set a state code and its parameters in
   the block at g_menu_system, change the flags of g_save_menu_flags or call the helpers. Types 6 to 11 store 0
   through `result` and return 1 (type 7 falls through into type 8). */
int menu_process_request_kr(int type, int value, int *result)
{
    int ret = 0;

    switch (type) {
    case 3:
            g_menu_system.next = value;
            break;
    case 4:
            snd_play_from_global_bank(4, 0, 0);
            menu_clear_confirm_pending();
            g_save_menu_flags = (g_save_menu_flags | SAVE_FLAG_SAVE_PAGE) & ~SAVE_FLAG_LOAD_PAGE;
            g_menu_system.is_loading = 0;
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, value, 0);
            break;
    case 5:
            snd_play_from_global_bank(4, 0, 0);
            g_save_menu_flags = (g_save_menu_flags | SAVE_FLAG_LOAD_PAGE) & ~SAVE_FLAG_SAVE_PAGE;
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, value, 0);
            g_menu_system.is_loading = 1;
            break;
    case 6: {
            int index = value >> 16;
            if (index != 0) {
                g_menu_system.scene_moby = g_map_targets[index];
            }
            g_menu_system.return_page = g_menu_system.current;
            g_menu_system.return_kind = g_menu_system.opened_as;
            g_menu_system.close_request = MENU_CLOSE_SCENE;
            g_menu_system.action_value = value & 0xFFFF;
            ret = 1;
            snd_play_menu_sound_if_enabled(0, 0x11);
            *result = 0;
            break;
        }
    case 7: {
            g_menu_system.action_value = value;
            g_menu_system.return_page = g_menu_system.current;
            g_menu_system.close_request = MENU_CLOSE_MOVIE;
            g_menu_system.return_kind = g_menu_system.opened_as;
            snd_play_menu_sound_if_enabled(0, 0x11);
            *result = 0;
        }
    case 8: {
            g_menu_system.return_page = g_menu_system.current;
            g_menu_system.return_kind = g_menu_system.opened_as;
            g_menu_system.close_request = MENU_CLOSE_MOVIE_IN_LANGUAGE;
            g_menu_system.action_value = value;
            ret = 1;
            snd_play_menu_sound_if_enabled(0, 0x11);
            *result = 0;
            break;
        }
    case 10: {
            g_menu_system.return_page = g_menu_system.current;
            g_menu_system.return_kind = g_menu_system.opened_as;
            g_menu_system.close_request = MENU_CLOSE_MOVIE_LANGUAGE_0;
            g_menu_system.action_value = value;
            ret = 1;
            snd_play_menu_sound_if_enabled(0, 0x11);
            *result = 0;
            break;
        }
    case 11: {
            g_menu_system.return_page = g_menu_system.current;
            g_menu_system.return_kind = g_menu_system.opened_as;
            g_menu_system.close_request = 7;
            ret = 1;
            snd_play_menu_sound_if_enabled(0, 0x11);
            *result = 0;
            break;
        }
    case 9:
            g_language = value;
            ret = 1;
            *result = 0;
            break;
    case 2:
            snd_play_menu_sound_if_enabled(2, 0x11);
            break;
    case 12:
            snd_play_from_global_bank(4, 0, 0);
            settings_store_four(0, 0, 0, 0);
            menu_set_size_limits_kr(0, 0);
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_QUESTION, (int)g_menu_system.current, 0);
            break;
    case 13:
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_PROGRESSIVE, (int)g_menu_system.current, 0);
    case 0:
    case 1:
    default:
            break;
    }
    return ret;
}
