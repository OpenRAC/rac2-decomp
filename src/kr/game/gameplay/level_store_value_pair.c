#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern UiState *g_ui_l00[] __attribute__((sda));

/* Stores two values in the level object, if one is loaded. */
void level_store_value_pair_kr(s32 first, s32 second) {
    UiState *base = g_ui_l00[0];
    s32 *values;
    if ((s32)base == 0) return;
    values = &base->hud.hud.meter.experience.width;
    values[0x79F0/4] = first;
    values[0x79F4/4] = second;
}
