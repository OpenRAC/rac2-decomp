#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int fast_dec_word_timer();
extern int math_random_int_range(int, int);
extern void value_set_and_smooth_pal(u8 *, u8 *, s32, s32, f32);
extern u8 *g_swamp_patrol_positions __attribute__((sda));

/* Clears the measured 0x350 word when it is set, then draws the new duration
   if the old one is still short. */
void swamp_beast_update_timers_pal(Moby *moby) {
    u8 *state = moby->pvars;
    u16 flags;

    if (*(u32 *)(state + 0x350) != 0) {
        *(u32 *)(state + 0x350) = 0;
        if (*(s32 *)(state + 0x330) < 167) {
            *(u32 *)(state + 0x330) = ((s32)(math_random_int_range(300, 360)) * 5 + 2) / 6;
        }
    }
    if (*(u32 *)(state + 0x244) != 1)
        fast_dec_word_timer(state + 0x330);
    flags = moby->state_time;
    if (flags < 65534)
        moby->state_time = flags + 1;
    fast_dec_word_timer(state + 0x32C);
    fast_dec_word_timer(state + 0x334);
    value_set_and_smooth_pal(moby, state + 0x250, 6, 1, 4.0f);
}


