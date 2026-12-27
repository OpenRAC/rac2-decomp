#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui_l08 __attribute__((sda));

/* Sets the two hooks of a slot (0 to 3) of the UI, if there is one. Returns 1 on success. */
int level_set_game_state_pair_us2(void *update_func, void *draw_func, unsigned int index)
{
    if (g_ui_l08 != 0 && index < 4) {
        g_ui_l08->hooks[index].update = update_func;
        g_ui_l08->hooks[index].draw = draw_func;
        return 1;
    }
    return 0;
}
