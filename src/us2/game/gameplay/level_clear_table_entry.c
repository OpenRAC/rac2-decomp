#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui __attribute__((sda));
/* Clears entry 0 or 1 of the level object table. */
void level_clear_table_entry_us2(int index)
{
    if ((unsigned int)index < 2) {
        g_ui->late_hooks[index].update = 0;
        g_ui->late_hooks[index].draw = 0;
    }
}
