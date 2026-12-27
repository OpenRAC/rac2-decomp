#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

extern UiState *g_ui;
extern char *list_menu_get_selected_record_pal(void *);
extern void menu_start_action_pal(int);
extern int ui_update_list_menu_l00_pal(int);

/* Menu selection callback: handles the pad flags and sends the selected record's key and value
   as a message when the confirm bit is set. */
int list_menu_selection_callback_pal(void)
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
        ui_update_list_menu_l00_pal(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui != 0) {
            char *data = list_menu_get_selected_record_pal(&g_ui->list_menu);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            menu_start_action_pal((int)&message);
        }
    }
    return result;
}
