#include "common.h"
#include "enums/message_mode.h"
#include "globals/modal_state.h"


extern ModalState g_modal_state_l00;

/* Owner-reviewed Qwen backlog: observed operations, not recovered original object boundaries. */

/* menu_get_saved_state: owner ABI/declaration review retained. */
/* extern declaration for global variable referenced in menu_get_saved_state */
extern unsigned int g_menu_saved_state;

/* Change resident state word from1 to2 only when the mode word equals7 */
/* Moves the menu state from 1 to 2, but only while the menu mode is 7. */
void menu_advance_state_in_mode_seven(void) {
    if (g_modal_state_l00.mode == MESSAGE_WEAPON_SELECT && g_modal_state_l00.phase == 1) {
        g_modal_state_l00.phase = 2;
    }
}

/* Returns true while the saved menu state is 7. */
int menu_is_state_seven(void)
{
    return g_menu_saved_state == 7;
}
