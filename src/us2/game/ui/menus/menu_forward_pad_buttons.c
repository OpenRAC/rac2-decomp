#include "include_asm.h"
#include "names.h"

extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_help_log_screen_update(int);

/* Passes the pad button flags to the menu helper. */
int help_log_page_update_us2(void) {
    resident_help_log_screen_update(g_menu_input_flags);
    return 0;
}

