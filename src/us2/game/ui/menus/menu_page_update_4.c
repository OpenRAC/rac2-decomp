#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern int g_menu_input_flags;
extern int resident_sound_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int sound_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_sound_screen_update(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_sound_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int sound_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_sound_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_progressive_scan_screen_update(int);
extern int menu_process_request(short, int, int *);

/* Handles button input for a menu page and, when the page handler says so, sends a menu request message. (USA v2.00) */
int progressive_scan_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
    {
        int request;
        if (resident_progressive_scan_screen_update(flags)) {
            request = 0;
            menu_process_request(13, 0, &request);
        }
    }
    return result;
}

extern void resident_progressive_scan_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int progressive_scan_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_progressive_scan_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_widescreen_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int widescreen_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_widescreen_screen_update(flags);
    return result;
}

extern void resident_widescreen_screen_draw(void);

/* Implementation matching decompiled output */
/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
long widescreen_page_draw_us2(void)
{
  SetupGifPaging(0);
  resident_widescreen_screen_draw();
  DoGifPaging();
  return 0;
}

