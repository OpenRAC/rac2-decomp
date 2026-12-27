#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/ui.h"

extern UiState *g_ui;
extern int resident_tab_screen_update(int);

/* Menu input handler: on confirm, sends the selected tab entry as a menu action message. */
int help_page_update_us2(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900) {
        result = 1;
    } else {
        resident_tab_screen_update(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui != 0) {
            char *data = tab_screen_get_selected_entry(&g_ui->tab_screen);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            menu_start_action((int)&message);
        }
    }
    return result;
}
