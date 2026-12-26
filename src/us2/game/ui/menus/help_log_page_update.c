#include "common.h"
#include "structs/pad.h"

extern int resident_help_log_screen_update(int);

/* Passes the pad button flags to the menu helper. */
int help_log_page_update_us2(void) {
    resident_help_log_screen_update(g_pad_state.pressed_unmasked);
    return 0;
}
