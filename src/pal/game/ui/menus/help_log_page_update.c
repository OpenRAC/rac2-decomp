#include "common.h"
#include "structs/pad.h"

extern int resident_help_log_screen_update(int);

/* Passes the menu input buttons on to the page handler. */
int help_log_page_update_pal(void) {
    resident_help_log_screen_update(g_pad_state.pressed_unmasked);
    return 0;
}
