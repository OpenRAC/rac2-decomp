#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"

extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern MenuSystem g_menu_system;
extern char *ref_L00_002D55E0_00 __attribute__((sda));
extern int resident_list_menu_set_selection_alt(int);
extern int small_list_menu_get_selected_record(char *);

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. (USA v2.00) */
int title_page_update_us2(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags;
    g_save_menu_flags = (g_save_menu_flags | 2) & ~4;
    flags = state->pressed_unmasked;
    if (flags & 0x10) {
        MenuSystem *root = &g_menu_system;
        int value = *(int *)((char *)root->current + 0xe0);
        int status;
        if (value != 0) {
            *(int *)&root->next = value;
        } else {
            switch (root->close_locked) {
            case 0: status = -1; goto finish;
            default: break;
            }
        }
        status = 0;
finish:
        return status;
    }
    if (flags & 0x900) result = 1;
    else {
        resident_list_menu_set_selection_alt(flags);
        if (((int)state->pressed_unmasked & 0x40) && ref_L00_002D55E0_00) {
            char *entry = (char *)small_list_menu_get_selected_record(ref_L00_002D55E0_00 + 0x3E9C8);
            struct { short unused; short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            if ((g_save_menu_screen == 6 || g_save_menu_screen == 13) && request.id == 5) {
                g_save_menu_screen = 12;
                g_save_menu_flags &= ~2;
            }
            menu_start_action((int)&request);
        }
    }
    return result;
}
