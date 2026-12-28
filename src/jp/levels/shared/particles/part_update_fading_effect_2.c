#include "names.h"
#include "structs/pad.h"
/*
 * Three particle updates of level 0, the nearest point on a path, and the small functions that the pages of the pause
 * menu call. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/menu.h"
#include "structs/particles/fading_drift_alt.h"
#include "structs/particles/growing_fading.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern void ui_draw_planet_screen_l00_jp(void);
extern int ui_update_helpdesk_screen_l00_jp(int argument);
extern void ui_draw_item_screen_l00_jp(void);
extern int ui_update_vibration_screen_l00_jp(int argument);
extern int ui_update_sound_screen_l00_jp(int argument);
extern void ui_draw_small_list_menu_l00_jp(void);
extern void ui_draw_item_list_screen_l00_jp(void);
extern void ui_draw_quick_select_screen_l00_jp(void);
extern void ui_draw_sound_screen_l00_jp(void);
extern void ui_draw_widescreen_screen_l00_jp(void);
extern void ui_draw_helpdesk_screen_l00_jp(void);
extern int ui_update_subtitles_screen_l00_jp(int argument);
extern void ui_draw_list_page_l00_jp(void);
extern void ui_draw_progressive_scan_screen_l00_jp(void);
extern int ui_update_popup_l00_jp(int argument);
extern void ui_draw_camera_screen_l00_jp(void);
extern int ui_update_controls_screen_l00_jp(int argument);
extern int ui_update_help_log_screen_l00_jp(int argument);
extern void menu_draw_module_prompts_jp(void);
extern void ui_draw_help_log_screen_l00_jp(void);
extern void ui_draw_map_screen_l00_jp(void);
extern void ui_draw_controls_screen_l00_jp(void);
extern void ui_draw_list_menu_l00_jp(void);
extern void ui_draw_vibration_screen_l00_jp(void);
extern int ui_update_map_screen_l00_jp(int argument);
extern int ui_update_widescreen_screen_l00_jp(int argument);
extern void ui_draw_subtitles_screen_l00_jp(void);

extern MenuSystem g_menu_system_l00;

extern void SetupGifPaging(long arg);

/* Draws the quick select page of the menu. */
int quick_select_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_quick_select_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws the items page of the menu. */
long long items_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_item_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int pad_run_input_update_return_zero_jp(void)
{
    ui_update_help_log_screen_l00_jp(g_pad_state.pressed_unmasked);
    return 0;
}

/* Draws the help log page of the menu. */
int help_log_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_help_log_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_update_input_callback_l00_jp(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_controls_screen_l00_jp(pressed);
    }
    return result;
}

/* Draws the controls page of the menu. */
int controls_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_controls_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws the camera page of the menu. */
unsigned long long camera_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_camera_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_update_input_callback_2_l00_jp(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_helpdesk_screen_l00_jp(pressed);
    }
    return result;
}

/* Draws the help desk page of the menu. */
unsigned long long helpdesk_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_helpdesk_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_update_input_callback_3_l00_jp(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_subtitles_screen_l00_jp(pressed);
    }
    return result;
}

/* Draws the subtitles page of the menu. */
int subtitles_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_subtitles_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_update_input_callback_4_l00_jp(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_vibration_screen_l00_jp(pressed);
    }
    return result;
}

/* Draws the vibration page of the menu. */
int vibration_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_vibration_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_update_input_callback_5_l00_jp(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_sound_screen_l00_jp(pressed);
    }
    return result;
}

/* Draws the sound page of the menu. */
int sound_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_sound_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws the progressive scan page of the menu. */
int progressive_scan_page_draw_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_progressive_scan_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_update_input_callback_6_l00_jp(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        ui_update_widescreen_screen_l00_jp(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
long setup_run_three_return_zero_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_widescreen_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
unsigned long long setup_run_three_return_zero_2_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_list_page_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_run_three_return_zero_3_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_item_list_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int input_update_return_zero_l00_jp(void)
{
    ui_update_popup_l00_jp(g_pad_state.pressed_unmasked);
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int input_update_return_zero_2_l00_jp(void)
{
    ui_update_popup_l00_jp(g_pad_state.pressed_unmasked);
    return 0;
}

/* Draws a part of the menu. Returns 0. */
long long setup_run_three_return_zero_4_l00_jp(void)
{
    SetupGifPaging(0);
    menu_draw_module_prompts_jp();
    DoGifPaging();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_run_three_return_zero_5_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_small_list_menu_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_run_three_return_zero_6_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_list_menu_l00_jp();
    DoGifPaging();
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int input_update_return_zero_3_l00_jp(void)
{
    ui_update_map_screen_l00_jp(g_pad_state.pressed_unmasked);
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_run_three_return_zero_7_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_map_screen_l00_jp();
    DoGifPaging();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_run_three_return_zero_8_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_planet_screen_l00_jp();
    DoGifPaging();
    return 0;
}
