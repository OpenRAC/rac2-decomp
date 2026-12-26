#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/math.h"

#include "pvars/wandering.h"
#include "structs/moby.h"


/* Moves the object toward a point, using one of two movement helpers depending on the mode. */
int dobbo_move_toward_point_pal(Moby *moby, char *target, s32 use_speed) {
    WanderingVars *vars = moby->pvars;
    int result;
    if (use_speed == 0) {
        result = moby_l01_turn_toward_target(moby, target);
    } else {
        result = moby_turn_toward_target_and_step(moby, (float *)target, vars->turn_speed);
    }
    return result;
}

extern void value_set_and_smooth_pal(char *moby, char *target, s32 use_speed, s32 a3, f32 f12);

/* Counts down the object's two timers, bumps its frame counter and updates its two effects (PAL: 50 Hz rates). */
void dobbo_tick_timers_effects_pal(Moby *moby) {
    WanderingVars *vars = moby->pvars;
    u16 ticks;
    FastDecTimer(&vars->call_delay);
    FastDecTimer(&vars->idle_frames);
    ticks = moby->state_time;
    if (ticks < 0xFFFF) {
        moby->state_time = ticks + 1;
    }
    joint_turn_update(moby, (char *)vars + 0x280, 0, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(moby, (char *)vars + 0x360, 0, 1, 1.5f);
}
