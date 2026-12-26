#include "common.h"
#include "structs/pad.h"

extern PadState g_pad_state;
extern char g_pause_menu_state[];
extern int g_resident_data_base __attribute__((sda));
extern int resident_list_page_update(int);
extern int list_page_get_selected_record(int);
extern void menu_start_action(int);

/* Handles input for a menu page with a preview: confirms or closes, passes buttons on, and starts the action of the selected record on X (PAL). */
int menu_page_update_with_preview_pal(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags = state[0x1C4 / 4];
    if (flags & 0x10) {
        char *root = g_pause_menu_state;
        int value = *(int *)(*(char **)(root + 0x14) + 0xE0);
        int status;
        if (value != 0) {
            *(int *)(root + 0x18) = value;
        } else {
            switch (*(int *)(root + 0x134)) {
            case 0:
                status = -1;
                goto finish;
            default:
                break;
            }
        }
        status = 0;
finish:
        return status;
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_list_page_update(flags);
        if ((state[0x1C4 / 4] & 0x40) && g_resident_data_base) {
            char *entry = (char *)list_page_get_selected_record(g_resident_data_base + 0x3F4A0);
            struct { short unused; unsigned short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 12);
            menu_start_action((int)&request);
        }
    }
    return result;
}
