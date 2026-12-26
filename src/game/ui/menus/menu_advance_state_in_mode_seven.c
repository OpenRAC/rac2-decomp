#include "common.h"

typedef struct {
    u8 prefix[0x40];
    s32 mode;
    u8 between[0x14];
    s32 state;
} StateTransitionView;

extern StateTransitionView g_menu_transition_state;

/* Owner-reviewed Qwen backlog: observed operations, not recovered original object boundaries. */

/* menu_get_saved_state: owner ABI/declaration review retained. */
/* extern declaration for global variable referenced in menu_get_saved_state */
extern unsigned int g_menu_saved_state;

/* Change resident state word from1 to2 only when the mode word equals7 */
/* Moves the menu state from 1 to 2, but only while the menu mode is 7. */
void menu_advance_state_in_mode_seven(void) {
    if (g_menu_transition_state.mode == 7 && g_menu_transition_state.state == 1) {
        g_menu_transition_state.state = 2;
    }
}

/* Returns true while the saved menu state is 7. */
int menu_is_state_seven(void)
{
    return g_menu_saved_state == 7;
}
