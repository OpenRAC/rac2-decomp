#include "common.h"
#include "structs/hero.h"
/* True when the resident flag word is set or the stage byte is 4. */

extern int g_target_lock_disabled_l18;

/* Returns 1 when the flag word is set or the stage byte is 4. */
int level_is_stage_flag_or_four(void) {
    int result = 0;
    if (g_target_lock_disabled_l18 != 0 || g_hero.vehicle_mode == 4) {
        result = 1;
    }
    return result;
}
