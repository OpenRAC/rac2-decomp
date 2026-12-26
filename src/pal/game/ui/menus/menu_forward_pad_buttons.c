#include "include_asm.h"
#include "names.h"

extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_help_log_screen_update(int);

/* Passes the menu input buttons on to the page handler. */
int help_log_page_update_pal(void) {
    resident_help_log_screen_update(g_menu_input_flags);
    return 0;
}

