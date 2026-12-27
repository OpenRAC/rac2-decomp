#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int sound_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_sound_screen(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int sound_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_sound_screen();
    DoGifPaging();
    return 0;
}

extern int menu_process_request(short, int, int *);

/* Handles button input for a menu page and, when the page handler says so, sends a menu request message. (USA v2.00) */
int progressive_scan_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
    {
        int request;
        if (ui_update_progressive_scan_screen(flags)) {
            request = 0;
            menu_process_request(13, 0, &request);
        }
    }
    return result;
}

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int progressive_scan_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_progressive_scan_screen();
    DoGifPaging();
    return 0;
}

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int widescreen_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_widescreen_screen(flags);
    return result;
}

/* Implementation matching decompiled output */
/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
long widescreen_page_draw_us2(void)
{
  SetupGifPaging(0);
  ui_draw_widescreen_screen();
  DoGifPaging();
  return 0;
}
