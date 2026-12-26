#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

/* func_US2_002D5C58, the v2.00 copy of func_002D5048. */
typedef struct {
    char reserved00[0x14];
    char *source;
    int value;
    char reserved1c[0x118];
    int fallback;
} CallbackState;
extern PadState g_pad_state;
extern unsigned char g_language;
extern int g_menu_selection_input_state __attribute__((nosda));
extern int g_screen_mode_values[2] __attribute__((sda));
/* Checks the buttons for a menu entry: returns 0 unless the selection matches, then reports accept, or cancel with state update. (USA v2.00) */
int controls_help_page_update_us2(int selection)
{
    CallbackState *state = &g_menu_system;
    g_menu_selection_input_state = g_screen_mode_values[g_language];
    if (*(int *)(state->source + 0xE8) != selection)
        return 0;
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) && state->fallback == 0)
        return 1;
    if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) {
        return menu_go_back();
    }
    return 0;
}
