#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern UiState *g_ui_l00[] __attribute__((sda));

/* Returns 1 if either of the two stored level values is non-zero. */
int level_has_value_pair_jp(void) {
    UiState *base = g_ui_l00[0];
    if (base != 0) {
        int *state = &base->hud.hud.meter.experience.width;
        if (state[0x79F0 / 4] != 0 || state[0x79F4 / 4] != 0)
            return 1;
    }
    return 0;
}
