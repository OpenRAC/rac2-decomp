#include "common.h"
#include "pvars/hopping_enemy.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"

extern void value_set_and_smooth_pal(s32, s32, s32, s32, f32);

/* Counts down the enemy's timers, ages it, and updates its glow effects. */
void hopping_enemy_tick_timers_pal(s32 moby_addr) {
    Moby *self = moby_addr;
    HoppingEnemyVars *vars = self->pvars;

    FastDecTimer(&vars->alert_timer);
    FastDecTimer(&vars->idle_timer);
    if (self->state_time <= 0xFFFE)
        self->state_time = self->state_time + 1;
    vars = &vars->head_turn;
    joint_turn_update(self, vars, 0, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(self, vars, 0, 1, 1.8f);
}
