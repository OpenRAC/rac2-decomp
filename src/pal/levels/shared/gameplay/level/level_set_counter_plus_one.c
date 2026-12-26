#include "common.h"
#include "pal_frames.h"
#include "structs/hero.h"
/* level_set_counter_plus_one_pal, the PAL copy of level_set_counter_plus_one: the same store of value + 1,
   scaled to 50 Hz, with a new test that skips it while ((short *)g_hero.move_lock_timer) is positive. */

extern int g_level_counter __attribute__((sda));

void level_set_counter_plus_one_pal(int value) {
    if (g_hero.move_lock_timer <= 0) {
        g_level_counter = PAL_FRAMES(value + 1);
    }
}
