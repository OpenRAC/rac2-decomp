#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"

/* The two compared keys live in small data, so this file is built with -G8.
   Their addresses differ from program to program, so they carry no level. */
extern UiState *g_ui;

extern int g_popup_hidden_menu_key __attribute__((sda));
extern int g_popup_shown_menu_key __attribute__((sda));

extern void popup_init_texts_hidden(char *);
extern void popup_init_texts_shown(char *);

/* Starts one of two menu actions, depending on which of two known keys is passed in. */
int card_prompts_enter(char *key)
{
    if (g_ui != 0) {
        if (key == (char *)&g_popup_hidden_menu_key)
            popup_init_texts_hidden(&g_ui->popup);
        else if (key == (char *)&g_popup_shown_menu_key)
            popup_init_texts_shown(&g_ui->popup);
    }
    return 0;
}

extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern PadState g_pad_state;
extern MenuSystem g_menu_system;
extern char *ref_L00_002D55E0_00 __attribute__((sda));
extern int resident_list_menu_set_selection_alt(int);
extern int small_list_menu_get_selected_record(char *);
extern void menu_start_action(int);

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_page_update(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags;
    g_save_menu_flags = (g_save_menu_flags | 2) & ~4;
    flags = state[0x1c4 / 4];
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900) result = 1;
    else {
        resident_list_menu_set_selection_alt(flags);
        if ((state[0x1c4 / 4] & 0x40) && ref_L00_002D55E0_00) {
            char *entry = (char *)small_list_menu_get_selected_record(ref_L00_002D55E0_00 + 0x3e430);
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
