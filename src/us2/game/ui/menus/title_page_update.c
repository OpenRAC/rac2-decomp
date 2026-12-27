#include "common.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"

extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern MenuSystem g_menu_system;
extern char *g_ui __attribute__((sda));

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. (USA v2.00) */
int title_page_update_us2(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags;
    g_save_menu_flags = (g_save_menu_flags | SAVE_FLAG_SAVE_PAGE) & ~SAVE_FLAG_LOAD_PAGE;
    flags = state->pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900) result = 1;
    else {
        ui_update_small_list_menu(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui) {
            char *entry = (char *)small_list_menu_get_selected_record(g_ui + 0x3E9C8);
            struct { short unused; short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            if ((g_save_menu_screen == SAVE_SCREEN_ASK_FORMAT || g_save_menu_screen == SAVE_SCREEN_ASK_CREATE) && request.id == 5) {
                g_save_menu_screen = SAVE_SCREEN_NO_SAVE_FILE;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
            }
            menu_start_action(&request);
        }
    }
    return result;
}
