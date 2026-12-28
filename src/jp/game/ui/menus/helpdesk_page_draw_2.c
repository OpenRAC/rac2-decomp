#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void ui_draw_sound_screen_jp(void);
extern int ui_update_vibration_screen_jp(int value);
extern int ui_update_sound_screen_jp(int value);
extern void ui_draw_helpdesk_screen_jp(void);
extern void ui_draw_vibration_screen_jp(void);
extern int ui_update_widescreen_screen_jp(int value);
extern void ui_draw_progressive_scan_screen_jp(void);
extern void ui_draw_subtitles_screen_jp(void);
extern int ui_update_subtitles_screen_jp(int value);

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

/* Draws the help desk page of the menu. */
unsigned long long helpdesk_page_draw_jp(void)
{
    SetupGifPaging(0);
    ui_draw_helpdesk_screen_jp();
    DoGifPaging();
    return 0;
}

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int subtitles_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_subtitles_screen_jp(flags);
    return result;
}

/* Draws the subtitles page of the menu. */
int subtitles_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_subtitles_screen_jp();
    DoGifPaging();
    return 0;
}

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int vibration_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_vibration_screen_jp(flags);
    return result;
}

/* Draws the vibration page of the menu. */
int vibration_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_vibration_screen_jp();
    DoGifPaging();
    return 0;
}

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int sound_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_sound_screen_jp(flags);
    return result;
}

/* Draws the sound page of the menu. */
int sound_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_sound_screen_jp();
    DoGifPaging();
    return 0;
}

/* Draws the progressive scan page of the menu. */
int progressive_scan_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_progressive_scan_screen_jp();
    DoGifPaging();
    return 0;
}

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int widescreen_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_widescreen_screen_jp(flags);
    return result;
}
