#include "common.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/ui.h"

/* The two compared keys live in small data, so this file is built with -G8.
   Their addresses differ from program to program, so they carry no level. */
extern UiState *g_ui;

extern int g_popup_hidden_menu_key __attribute__((sda));
extern int g_popup_shown_menu_key __attribute__((sda));
extern void popup_init_texts_hidden(char *);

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
extern char *g_ui_l00 __attribute__((sda));

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_page_update(void)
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
        if (((int)state->pressed_unmasked & 0x40) && g_ui_l00) {
            char *entry = (char *)small_list_menu_get_selected_record(g_ui_l00 + 0x3e430);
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
