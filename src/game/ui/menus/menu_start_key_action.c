#include "common.h"
#include "structs/pad.h"

/* The two compared keys live in small data, so this file is built with -G8.
   Their addresses differ from program to program, so they carry no level. */
extern char *g_resident_data_base;

extern int g_popup_hidden_menu_key __attribute__((sda));
extern int g_popup_shown_menu_key __attribute__((sda));

extern void popup_init_texts_hidden(char *);
extern void popup_init_texts_shown(char *);

/* Starts one of two menu actions, depending on which of two known keys is passed in. */
int menu_start_key_action(char *key)
{
    if (g_resident_data_base != 0) {
        if (key == (char *)&g_popup_hidden_menu_key)
            popup_init_texts_hidden(g_resident_data_base + 0x3CAA8);
        else if (key == (char *)&g_popup_shown_menu_key)
            popup_init_texts_shown(g_resident_data_base + 0x3CAA8);
    }
    return 0;
}

extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern PadState g_pad_state;
extern char g_pause_menu_state[];
extern char *ref_L00_002D55E0_00 __attribute__((sda));
extern int resident_list_menu_set_selection_alt(int);
extern int small_list_menu_get_selected_record(char *);
extern void menu_start_action(int);

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int menu_page_handle_input_close(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags;
    g_save_menu_flags = (g_save_menu_flags | 2) & ~4;
    flags = state[0x1c4 / 4];
    if (flags & 0x10) {
        char *root = g_pause_menu_state;
        int value = *(int *)(*(char **)(root + 0x14) + 0xe0);
        int status;
        if (value != 0) {
            *(int *)(root + 0x18) = value;
        } else {
            switch (*(int *)(root + 0x134)) {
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
        if ((state[0x1c4 / 4] & 0x40) && ref_L00_002D55E0_00) {
            char *entry = (char *)small_list_menu_get_selected_record(ref_L00_002D55E0_00 + 0x3e430);
            struct { short unused; short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 12);
            if ((g_save_menu_screen == 6 || g_save_menu_screen == 13) && request.id == 5) {
                g_save_menu_screen = 12;
                g_save_menu_flags &= ~2;
            }
            menu_start_action((int)&request);
        }
    }
    return result;
}
