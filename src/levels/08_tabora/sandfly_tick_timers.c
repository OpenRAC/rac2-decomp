#include "common.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

typedef struct { u8 pad[0x100]; } Ent;

extern void moby_set_ease_target_height(Ent *, f32);

/* Counts down the creature's timers and ages it by one frame. */
void sandfly_tick_timers(char *moby) {
    Moby *self = moby;
    SandflyVars *vars = self->pvars;

    if (self->command != 0) {
        self->command = 0;
        if (vars->life < 0xC8) {
            vars->life = (s16)math_random_int_range(0x12C, 0x168);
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
    if (self->state >= 2) {
        moby_set_ease_target_height((Ent *)self, vars->lowest_z);
    }
}
