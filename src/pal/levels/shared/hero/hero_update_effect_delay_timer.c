#include "structs/hero.h"
#include "names.h"
/* Tick reads use the real SDA word and its absolute-address alias.
   PAL timing: initial delay 25 frames, subsequent bias 17 frames. */



extern s32 g_frame_l00_counter __attribute__((sda));

extern s32 ref_L00_002A5310_00;

extern s32 math_random_int_below(s32);

/* One-shot delay timer: the first pass stamps the resident block, the second one asks
   the helper twice and stores the sum of the two answers. */
void hero_update_effect_delay_timer_pal(void)
{
    Hero *hero_bytes = &g_hero;
    s32 first_delay;
    s32 second_delay;
    s32 biased_delay;
    s32 tick;

    if (hero_bytes->blink_fired != 0)
        return;
    if (hero_bytes->blink_range == 0) {
        hero_bytes->blink_deadline = ref_L00_002A5310_00 + 25;
        return;
    }
    if (g_frame_l00_counter > hero_bytes->blink_deadline) {
        hero_bytes->blink_fired = 1;
        first_delay = math_random_int_below(hero_bytes->blink_range);
        second_delay = math_random_int_below(hero_bytes->blink_range);
        biased_delay = first_delay + 17;
        tick = ref_L00_002A5310_00;
        tick = tick + biased_delay;
        tick = tick + second_delay;
        hero_bytes->blink_deadline = tick;
    }
}
