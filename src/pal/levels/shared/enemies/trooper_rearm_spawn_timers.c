#include "common.h"
#include "pal_frames.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"

/* trooper_rearm_spawn_timers_pal, the PAL copy of trooper_rearm_spawn_timers: the same C, where the spawn counters
   are scaled to 50 Hz. */
extern int g_trooper_rearm_threshold __attribute__((sda));
extern int g_trooper_spawn_delay_min __attribute__((sda));
extern int g_trooper_spawn_delay_max __attribute__((sda));
extern int g_trooper_rearm_timer_init __attribute__((sda));


/* Re-arms the frame's four spawn slots, bumps the object's counter and re-runs the stage. */
void trooper_rearm_spawn_timers_pal(Moby *moby) {
    TrooperVars *vars = moby->pvars;

    if (vars->was_woken != 0) {
        vars->was_woken = 0;
        if (vars->alert_timer < PAL_FRAMES(g_trooper_rearm_threshold))
            vars->alert_timer =
                PAL_FRAMES(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max));
    }
    if (FastDecTimer(&vars->alert_timer) == 0)
        vars->look_timer = PAL_FRAMES(g_trooper_rearm_timer_init);
    FastDecTimer(&vars->attack_delay);
    FastDecTimer(&vars->rest_timer);
    FastDecTimer((u16 *)&vars->look_timer);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    joint_turn_set_cheat_scale((s32)vars->torso, &vars->more.torso_joint.manip.joint, 4, 1, 1.9f);
}
