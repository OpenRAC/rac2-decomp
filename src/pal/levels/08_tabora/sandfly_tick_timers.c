#include "common.h"
#include "pal_frames.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern void moby_set_ease_target_height(Moby *, f32);

/* Counts down the sandfly timers; the +0x1BA one gets a fresh random value (PAL: 50 Hz scaled) when it is flagged. */
void sandfly_tick_timers_pal(char *moby_in) {
    Moby *moby = moby_in;
    SandflyVars *vars = moby->pvars;

    if (moby->command != 0) {
        moby->command = 0;
        if (vars->life < 0xa7) {
            vars->life = (s16)(PAL_FRAMES(math_random_int_range(0x12C, 0x168)));
        }
    }
    if (vars->attack_kind == 2) {
        FastDecTimer(&vars->life);
    }
    if (moby->state_time < 0x7FFD) {
        moby->state_time += 1;
    }
    FastDecTimer(&vars->timer);
    FastDecTimer(&vars->attack_delay);
    if (moby->state >= 2) {
        moby_set_ease_target_height((Moby *)moby, vars->lowest_z);
    }
}
