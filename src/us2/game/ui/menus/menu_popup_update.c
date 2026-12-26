#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"

typedef struct { char reserved00[0x1C4]; int flags; } MenuGameState;
typedef struct { short reserved00, key; int value; } MenuMessage;
extern PadState g_pad_state;
extern UiState *g_ui[] __attribute__((sda));
extern int menu_get_counter(void);
extern int menu_get_mode(void);
extern void menu_clear_counter(void);
extern void data_set_small_value_and_refresh(int, int);
extern int resident_tab_screen_update_alt(int);
extern char *tab_screen_get_selected_entry(void *);
extern void menu_start_action(int);

/* Handles input for a pop-up menu: leaves at once if the game is in a special state, otherwise reports cancel or accept and sends the preview message. (USA v2.00) */
int options_page_update_us2(void)
{
    MenuMessage message;
    int result = 0;
    MenuGameState *state;
    int flags;
    if (menu_get_counter() == 2 && menu_get_mode() == 9) {
        menu_clear_counter();
        data_set_small_value_and_refresh(-1, 0);
        return 1;
    }
    menu_clear_counter();
    state = (MenuGameState *)&g_pad_state;
    flags = state->flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_tab_screen_update_alt(flags);
        if ((state->flags & 0x40) && g_ui[0] != 0) {
            char *data = tab_screen_get_selected_entry(&g_ui[0]->tab_screen);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            menu_start_action((int)&message);
        }
    }
    return result;
}
