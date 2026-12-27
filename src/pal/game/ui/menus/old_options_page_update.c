#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/ui.h"

extern UiState *g_ui __attribute__((sda));
extern int resident_list_page_update(int);
extern int list_page_get_selected_record(int);

/* Handles input for a menu page with a preview: confirms or closes, passes buttons on, and starts the action of the selected record on X (PAL). */
int old_options_page_update_pal(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_list_page_update(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui) {
            char *entry = (char *)list_page_get_selected_record(&g_ui->list_page);
            struct { short unused; unsigned short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action((int)&request);
        }
    }
    return result;
}
