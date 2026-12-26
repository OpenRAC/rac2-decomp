#include "common.h"
#include "pal_units.h"
#include "game/moby.h"

#include "structs/moby.h"
extern void anim_start_blended_pal(void *, int, int, int);

/* Positions A0 with four angles, then moves it kind six to kind two of length ten. */
void moby_start_anim_fast_pal(Moby *moby) {
    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(20)), PAL_SPEED(PER_SEC_SQ(114)),
                  PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
    moby_set_state(moby, 6, 3);
    if (moby->next_seq != 2)
        anim_start_blended_pal(moby, 2, 0, 8);
}


/* Positions A0 with four angles, then moves it kind ten to kind six of length five. */
void moby_start_anim_slow_pal(Moby *moby) {
    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(20)), PAL_SPEED(PER_SEC(4)),
                  PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
    moby_set_state(moby, 10, 4);
    if (moby->next_seq != 6)
        anim_start_blended_pal(moby, 6, 0, 4);
}
