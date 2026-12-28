#include "common.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/modal_state.h"
#include "globals/screen_width.h"

extern ModalState g_modal_state;

/* Sets two size limits, using the defaults 64 and 16 when a value is zero. */
void menu_set_size_limits_kr(int first, int second) {
    int first_limit = 96;
    int second_limit = 16;
    if (first != 0) first_limit = first;
    if (second != 0) second_limit = second;
    g_modal_state.accept_mask = first_limit;
    g_modal_state.cancel_mask = second_limit;
}
