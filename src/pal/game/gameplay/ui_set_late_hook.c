#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui __attribute__((sda));
/* Sets the update and the draw function of late hook 0 or 1 of the UI. Returns 1 on success. */
int ui_set_late_hook_pal(void *update_func, void *draw_func, int slot)
{
    if (g_ui != 0 && (unsigned int)slot < 2) {
        g_ui->late_hooks[slot].update = update_func;
        g_ui->late_hooks[slot].draw = draw_func;
        return 1;
    }
    return 0;
}
