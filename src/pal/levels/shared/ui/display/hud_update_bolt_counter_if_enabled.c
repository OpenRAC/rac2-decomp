#include "common.h"
#include "structs/ui_pal.h"
extern UiState *g_ui_l00;
extern void UpdateBoltCounter(int);

/* Updates the bolt counter when it is enabled (PAL). */
void hud_update_bolt_counter_if_enabled_pal(int argument)
{
    if ((int)g_ui_l00 != 0) {
        UpdateBoltCounter(argument);
    }
}

extern void DrawBoltCounterDeltas(int);

/* Draws the bolt counter deltas when it is enabled (PAL). */
void hud_draw_bolt_counter_deltas_if_enabled_pal(int argument)
{
    if ((int)g_ui_l00 != 0) {
        DrawBoltCounterDeltas(argument);
    }
}
