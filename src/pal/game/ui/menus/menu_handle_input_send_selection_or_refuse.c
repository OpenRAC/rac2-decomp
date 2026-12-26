#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

typedef struct { char reserved[0x1C4]; int flags; } CallbackMenuState;
extern UiState *g_ui;
extern MenuSystem g_menu_system;
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern PadState g_pad_state;
extern int resident_tab_screen_update_alt(int);
extern char *tab_screen_get_selected_entry(void *);
extern void menu_start_action(int);

/* Handles input on the pause menu list: starts the selected entry's action on confirm, closes or refuses on cancel, and plays the refuse sound for an entry with no value. (PAL copy) */
int special_page_update_pal(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    CallbackMenuState *state = (CallbackMenuState *)&g_pad_state;
    int flags = state->flags;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_tab_screen_update_alt(flags);
        if ((state->flags & 0x40) && g_ui != 0) {
            char *data = tab_screen_get_selected_entry(&g_ui->tab_screen);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            if (message.value == 0)
                snd_play_from_global_bank(5, 0, 0);
            menu_start_action((int)&message);
        }
    }
    return result;
}
