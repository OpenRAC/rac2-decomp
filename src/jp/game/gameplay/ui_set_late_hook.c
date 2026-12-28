#include "common.h"
#include "structs/ui_kr.h"

extern UiState *g_ui __attribute__((sda));
/* Sets the update and the draw function of late hook 0 or 1 of the UI. Returns 0 if there is no UI yet or no such
   slot, otherwise 1. */
int ui_set_late_hook_jp(void *update_func, void *draw_func, int slot)
{
    if (g_ui != 0 && (unsigned int)slot < 2) {
        g_ui->late_hooks[slot].update = update_func;
        g_ui->late_hooks[slot].draw = draw_func;
        return 1;
    }
    return 0;
}
