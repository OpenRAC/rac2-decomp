#include "common.h"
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
void trooper_rearm_spawn_timers_pal(Moby *object) {
    TrooperVars *frame = object->pvars;

    if (frame->was_woken != 0) {
        frame->was_woken = 0;
        if (frame->alert_timer < ((s32)(g_trooper_rearm_threshold) * 5 + 2) / 6)
            frame->alert_timer =
                ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
    }
    if (FastDecTimer(&frame->alert_timer) == 0)
        frame->look_timer = ((s32)(g_trooper_rearm_timer_init) * 5 + 2) / 6;
    FastDecTimer(&frame->attack_delay);
    FastDecTimer(&frame->rest_timer);
    FastDecTimer((u16 *)&frame->look_timer);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    joint_turn_set_cheat_scale((s32)frame->torso, &frame->more.torso_joint.manip.joint, 4, 1, 1.9f);
}
