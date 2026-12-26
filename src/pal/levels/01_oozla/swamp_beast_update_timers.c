#include "include_asm.h"

#include "common.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
extern int fast_dec_word_timer();
extern int math_random_int_range(int, int);
extern void value_set_and_smooth_pal(u8 *, u8 *, s32, s32, f32);
extern u8 *g_swamp_patrol_positions __attribute__((sda));

/* Clears the measured 0x350 word when it is set, then draws the new duration
   if the old one is still short. */
void swamp_beast_update_timers_pal(Moby *moby) {
    OozlaSwampBeastVars *state = moby->pvars;
    u16 flags;

    if (state->glow_effect != 0) {
        state->glow_effect = 0;
        if (state->timer < 167) {
            state->timer = ((s32)(math_random_int_range(300, 360)) * 5 + 2) / 6;
        }
    }
    if ((u32)state->aim.found != 1)
        fast_dec_word_timer(&state->timer);
    flags = moby->state_time;
    if (flags < 65534)
        moby->state_time = flags + 1;
    fast_dec_word_timer(&state->handle);
    fast_dec_word_timer(&state->timer_334);
    value_set_and_smooth_pal(moby, &state->joint6_turn, 6, 1, 4.0f);
}


