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

extern void ui_draw_popup_jp(void);

/* Draws a menu page between the start and end of screen drawing. */
long long card_prompts_draw_jp(void)
{
    SetupGifPaging(0);
    ui_draw_popup_jp();
    DoGifPaging();
    return 0;
}

extern void ui_draw_small_list_menu_jp(void);

/* Draws a second kind of menu page between the start and end of screen drawing. */
int title_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_small_list_menu_jp();
    DoGifPaging();
    return 0;
}

extern void ui_draw_list_menu_jp(void);

/* Draws a third kind of menu page between the start and end of screen drawing. */
int title_options_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_list_menu_jp();
    DoGifPaging();
    return 0;
}

extern int ui_update_map_screen_jp(int);

/* Draws a menu page using the current button state. */
int planets_map_update_jp(void) {
    ui_update_map_screen_jp(g_pad_state.pressed_unmasked);
    return 0;
}

extern void ui_draw_map_screen_jp(void);

/* Draws a fourth kind of menu page between the start and end of screen drawing. */
int planets_map_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_map_screen_jp();
    DoGifPaging();
    return 0;
}

extern int g_current_map_index __attribute__((sda));
extern volatile unsigned char g_mission_active_flag __attribute__((sda));
extern int g_selected_map_index;
extern MapOverlay g_map_overlay_state;
extern void menu_set_pause_scale_inverse(float);
extern int ui_update_planet_screen_jp(int);

/* Reads the buttons on the page-select menu: cancel closes, confirm picks the highlighted page and plays a sound or starts the change. */
int planet_info_update_jp(void)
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
            } else if (stub_empty_23() && stub_empty_24()) {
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
        ui_update_planet_screen_jp(flags);
    }
finish:
    return result;
}

extern void ui_draw_planet_screen_jp(void);

/* Draws a fifth kind of menu page between the start and end of screen drawing. */
int planet_info_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_planet_screen_jp();
    DoGifPaging();
    return 0;
}
