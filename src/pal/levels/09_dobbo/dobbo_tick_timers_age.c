#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
/* dobbo_tick_timers_age_pal, the PAL copy of dobbo_tick_timers_age: the same C, where g_dobbo_timer_value is read as
   a word and scaled to 50 Hz, both in the test and in the store to 0x26C. */
#include "pvars/dobbo_path_enemy.h"
#include "structs/moby.h"

extern s32 g_dobbo_timer_value __attribute__((sda));

/* Ticks the object's two timers and its age counter, refilling the timers when needed (PAL: 50 Hz timings). */
void dobbo_tick_timers_age_pal(char *moby) {
    Moby *self = moby;
    DobboPathEnemyVars *vars = self->pvars;
    u16 age;
    if (vars->was_hit != 0
        || (vars->aim.found == 1
            && vars->dobbo_timer < PAL_FRAMES(g_dobbo_timer_value / 2))) {
        vars->dobbo_timer = PAL_FRAMES(g_dobbo_timer_value);
        vars->was_hit = 0;
    }
    FastDecTimer(&vars->dobbo_timer);
    FastDecTimer(&vars->timer_26E);
    age = self->state_time;
    if (age < 0xFFFF) {
        self->state_time = age + 1;
    }
}
