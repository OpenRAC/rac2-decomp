#include "include_asm.h"
#include "names.h"
typedef struct {
    char reserved00[0x1C0];
    int message;
    int flags;
} MenuGameState;
typedef struct {
    char reserved00[0x14];
    char *source;
    int value;
    char reserved1c[0x118];
    int fallback;
} CallbackState;
extern MenuGameState g_pad_state;
extern CallbackState g_pause_menu_state;
extern int resident_item_menu_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the current message to the page handler. (USA v2.00) */
int menu_page_update_pass_message_us2(void)
{
    int flags = g_pad_state.flags;
    int result = 0;
    if (flags & 0x10) {
        int value = *(int *)(g_pause_menu_state.source + 0xE0);
        if (value != 0)
            g_pause_menu_state.value = value;
        else if (g_pause_menu_state.fallback == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_item_menu_update(g_pad_state.message);
    return result;
}
