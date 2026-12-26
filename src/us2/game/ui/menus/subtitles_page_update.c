#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern int g_menu_input_flags;
extern int resident_subtitles_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int subtitles_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_subtitles_screen_update(flags);
    return result;
}
