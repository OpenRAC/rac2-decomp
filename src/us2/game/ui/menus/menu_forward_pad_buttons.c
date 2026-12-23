#include "include_asm.h"
#include "names.h"

extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_simple_page_update(int);

/* Passes the pad button flags to the menu helper. */
int menu_forward_pad_buttons_us2(void) {
    resident_simple_page_update(g_menu_input_flags);
    return 0;
}

