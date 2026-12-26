#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern int g_menu_input_flags;
extern int resident_vibration_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int vibration_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_vibration_screen_update(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_vibration_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int vibration_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_vibration_screen_draw();
    DoGifPaging();
    return 0;
}

