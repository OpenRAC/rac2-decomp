#include "common.h"
#include "structs/pad.h"

extern int D_L00_001A904C_3 __attribute__((sda));
typedef struct {
    char reserved00[0x14];
    char *source;
    int value;
    char reserved1c[0x118];
    int fallback;
} CallbackState;
extern CallbackState g_pause_input_state;
extern PadState g_pad_state;
extern int module_l00_call_handler_with_arg_12(int);
extern char *tab_screen_get_selected_entry(int);
extern void menu_start_action(int);

/* Menu input callback: reports the pending value or 1 for confirm/cancel; otherwise forwards the input flags to a level module handler and, when the 0x40 button is pressed, starts the action of the selected tab menu entry. */
int pad_update_input_callback_with_request_us2(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags = state[0x1C4 / 4];

    if (flags & 0x10) {
        int value = *(int *)(g_pause_input_state.source + 0xE0);

        if (value != 0)
            g_pause_input_state.value = value;
        else if (g_pause_input_state.fallback == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }
    if (flags & 0x900)
        result = 1;
    else {
        module_l00_call_handler_with_arg_12(flags);
        if ((state[0x1C4 / 4] & 0x40) && D_L00_001A904C_3) {
            char *entry = (char *)tab_screen_get_selected_entry(D_L00_001A904C_3 + 0x3C160);
            struct { short unused; unsigned short id; int value; } request;

            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action((int)&request);
        }
    }
    return result;
}
