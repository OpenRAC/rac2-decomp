#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui __attribute__((sda));
/* Sets the update and the draw function of late hook 0 or 1 of the UI. Returns 1 on success. */
int level_set_table_entry_us2(void *update_func, void *draw_func, int index)
{
    if (g_ui != 0 && (unsigned int)index < 2) {
        g_ui->late_hooks[index].update = update_func;
        g_ui->late_hooks[index].draw = draw_func;
        return 1;
    }
    return 0;
}
