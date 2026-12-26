#include "common.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* sandfly_tick_timers_pal, the PAL copy of sandfly_tick_timers: the same C, where scale func_327898(0x12C, 0x168); rename func_327898 becomes math_random_int_range; rename func_2F9A90 becomes FastDecTimer; rename func_329EC0 becomes moby_set_ease_target_height. */

typedef struct { u8 pad[0x100]; } Ent;

extern void moby_set_ease_target_height(Ent *, f32);

/* Counts down the sandfly timers; the +0x1BA one gets a fresh random value (PAL: 50 Hz scaled) when it is flagged. */
void sandfly_tick_timers_pal(char *moby_in) {
    Moby *moby = moby_in;
    SandflyVars *vars = moby->pvars;

    if (moby->command != 0) {
        moby->command = 0;
        if (vars->life < 0xa7) {
            vars->life = (s16)(((int)(math_random_int_range(0x12C, 0x168)) * 5 + 2) / 6);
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
        moby_set_ease_target_height((Ent *)moby, vars->lowest_z);
    }
}
