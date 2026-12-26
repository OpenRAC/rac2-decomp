#include "common.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* slot_timers_update_pal, the PAL copy of slot_timers_update: the same C, with the three
   timer values scaled to 50 Hz. */

extern s32 g_slot_timer_threshold __attribute__((sda));

extern s32 g_guard_cooldown_min __attribute__((sda));

extern s32 g_guard_cooldown_max __attribute__((sda));

extern s32 g_slot_timer_reset_value __attribute__((sda));

extern f32 g_slot_timer_effect_param __attribute__((sda));


extern void value_set_and_smooth_pal(void *arg0, void *arg1, s32 arg2, f32 x, s32 arg3);

/* Steps the measured slot timer and restarts the tracked sub-object. */
void slot_timers_update_pal(Moby *moby) {
    TrooperVars *vars = moby->pvars;
    u16 counter;

    if (vars->was_woken != 0) {
        vars->was_woken = 0;
        if (*(s16 *)&vars->alert_timer < (g_slot_timer_threshold * 5 + 2) / 6)
            *(s16 *)&vars->alert_timer = ((s32)(math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max)) * 5 + 2) / 6;
    }
    if (FastDecTimer(&vars->alert_timer) == 0)
        *(u16 *)&vars->look_timer = (g_slot_timer_reset_value * 5 + 2) / 6;
    FastDecTimer(&vars->attack_delay);
    FastDecTimer((u8 *)vars + 0x2E6);
    FastDecTimer(&vars->look_timer);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
    value_set_and_smooth_pal(*(void **)&vars->torso, (u8 *)vars + 0x420, 3, g_slot_timer_effect_param, 1);
}
