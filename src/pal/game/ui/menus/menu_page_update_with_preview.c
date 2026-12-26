#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

extern PadState g_pad_state;
extern MenuSystem g_menu_system;
extern UiState *g_ui __attribute__((sda));
extern int resident_list_page_update(int);
extern int list_page_get_selected_record(int);
extern void menu_start_action(int);

/* Handles input for a menu page with a preview: confirms or closes, passes buttons on, and starts the action of the selected record on X (PAL). */
int old_options_page_update_pal(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags = state[0x1C4 / 4];
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_list_page_update(flags);
        if ((state[0x1C4 / 4] & 0x40) && g_ui) {
            char *entry = (char *)list_page_get_selected_record(&g_ui->list_page);
            struct { short unused; unsigned short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action((int)&request);
        }
    }
    return result;
}
