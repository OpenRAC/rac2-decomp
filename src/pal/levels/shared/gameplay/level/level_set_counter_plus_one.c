#include "common.h"
#include "structs/hero.h"
/* func_PAL_L05_00328198, the PAL copy of func_L05_003263F8: the same store of value + 1,
   scaled to 50 Hz, with a new test that skips it while ((short *)g_hero.move_lock_timer) is positive. */

extern int g_level_counter __attribute__((sda));

void level_set_counter_plus_one_pal(int value) {
    if (g_hero.move_lock_timer <= 0) {
        g_level_counter = ((s32)(value + 1) * 5 + 2) / 6;
    }
}
