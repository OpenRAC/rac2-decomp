#include "include_asm.h"
#include "names.h"

extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_simple_page_update(int);

/* Passes the menu input buttons on to the page handler. */
int menu_forward_pad_buttons_pal(void) {
    resident_simple_page_update(g_menu_input_flags);
    return 0;
}

