#include "common.h"
#include "pal_frames.h"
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
void slot_timers_update_pal(Moby *object) {
    TrooperVars *state = object->pvars;
    u16 age;

    if (state->was_woken != 0) {
        state->was_woken = 0;
        if (state->alert_timer < PAL_FRAMES(g_slot_timer_threshold))
            state->alert_timer = PAL_FRAMES(math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max));
    }
    if (FastDecTimer(&state->alert_timer) == 0)
        state->look_timer = PAL_FRAMES(g_slot_timer_reset_value);
    FastDecTimer(&state->attack_delay);
    FastDecTimer((u8 *)state + 0x2E6);
    FastDecTimer(&state->look_timer);
    age = object->state_time;
    if (age <= 0xFFFE)
        object->state_time = age + 1;
    value_set_and_smooth_pal(state->torso, (u8 *)state + 0x420, 3, g_slot_timer_effect_param, 1);
}
