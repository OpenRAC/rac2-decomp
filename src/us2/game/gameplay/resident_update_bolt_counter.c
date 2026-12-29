#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern void UpdateBoltCounter(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter_us2(void) {
    if (g_ui != 0)
        UpdateBoltCounter();
}
