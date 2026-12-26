#include "common.h"
#include "structs/hero.h"
/* level_store_value_plus_one_us2, v2.00's own function (no v1.01 counterpart): while the short at
 g_hero.move_lock_timer is not positive, stores its argument plus one in a small level variable, which sits at
 * another address in levels 10 and 15, hence the ref_ name. */
extern int ref_US2_L05_00327640_00 __attribute__((sda));

void level_store_value_plus_one_us2(int value)
{
    if (g_hero.move_lock_timer <= 0) {
        ref_US2_L05_00327640_00 = value + 1;
    }
}
