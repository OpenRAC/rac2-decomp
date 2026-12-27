#include "common.h"
#include "pal_frames.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern void moby_set_ease_target_height(Moby *, f32);

/* Counts down the sandfly timers; the +0x1BA one gets a fresh random value (PAL: 50 Hz scaled) when it is flagged. */
void sandfly_tick_timers_pal(char *moby) {
    Moby *self = moby;
    SandflyVars *vars = self->pvars;

    if (self->command != 0) {
        self->command = 0;
        if (vars->life < 0xa7) {
            vars->life = (s16)(PAL_FRAMES(math_random_int_range(0x12C, 0x168)));
        }
    }
    if (vars->attack_kind == 2) {
        FastDecTimer(&vars->life);
    }
    if (self->state_time < 0x7FFD) {
        self->state_time += 1;
    }
    FastDecTimer(&vars->timer);
    FastDecTimer(&vars->attack_delay);
    if (self->state >= SANDFLY_DIGS) {
        moby_set_ease_target_height((Moby *)self, vars->lowest_z);
    }
}
