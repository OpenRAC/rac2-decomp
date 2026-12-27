#include "common.h"
#include "structs/ui_us2.h"
extern UiState *g_ui_l00;
extern void UpdateBoltCounter(int);

/* Updates the bolt counter when the counter base is set. */
void hud_update_bolt_counter_if_enabled_us2(int argument)
{
    if ((int)g_ui_l00 != 0) {
        UpdateBoltCounter(argument);
    }
}
