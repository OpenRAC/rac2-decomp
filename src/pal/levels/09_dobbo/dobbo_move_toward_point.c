#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/math.h"

#include "pvars/wandering.h"
#include "structs/moby.h"


/* Moves the object toward a point, using one of two movement helpers depending on the mode. */
int dobbo_move_toward_point_pal(Moby *obj, char *dest, s32 mode) {
    WanderingVars *vars = obj->pvars;
    int result;
    if (mode == 0) {
        result = moby_turn_toward_target_l01(obj, dest);
    } else {
        result = moby_turn_toward_target_and_step(obj, (float *)dest, vars->turn_speed);
    }
    return result;
}

extern void value_set_and_smooth_pal(char *moby, char *target, s32 use_speed, s32 a3, f32 f12);

/* Counts down the object's two timers, bumps its frame counter and updates its two effects (PAL: 50 Hz rates). */
void dobbo_tick_timers_effects_pal(Moby *obj) {
    WanderingVars *vars = obj->pvars;
    u16 frames;
    FastDecTimer(&vars->call_delay);
    FastDecTimer(&vars->idle_frames);
    frames = obj->state_time;
    if (frames < 0xFFFF) {
        obj->state_time = frames + 1;
    }
    joint_turn_update(obj, &vars->head_turn, 0, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(obj, &vars->neck_turn.manip.joint, 0, 1, 1.5f);
}
