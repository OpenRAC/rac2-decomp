#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui[] __attribute__((sda));
extern void meter_show(void *, int);

/* Passes a value on to another part of the level object, if one is loaded. */
void level_forward_value_b_us2(int value) {
    if (g_ui[0] != 0)
        meter_show(&g_ui[0]->hud.hud.meter, value);
}

typedef int BatchA_A08_s32;
extern UiState *g_ui_l00[] __attribute__((sda));

/* A08-sda-offset-40 freshly exact-verified under family reservation */
/* Stores two values in the level object, if one is loaded. */
void level_store_value_pair_us2(BatchA_A08_s32 first, BatchA_A08_s32 second) {
    UiState *base = g_ui_l00[0];
    BatchA_A08_s32 *values;
    if ((BatchA_A08_s32)base == 0) return;
    values = &base->hud.hud.meter.experience.width;
    values[0x79F0/4] = first;
    values[0x79F4/4] = second;
}

/* Returns 1 if either of the two stored level values is non-zero. */
int level_has_value_pair_us2(void) {
    UiState *base = g_ui_l00[0];
    if (base != 0) {
        int *state = &base->hud.hud.meter.experience.width;
        if (state[0x79F0 / 4] != 0 || state[0x79F4 / 4] != 0)
            return 1;
    }
    return 0;
}
