#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"
/* Tick reads use the real SDA word and its absolute-address alias.
   PAL timing: initial delay 25 frames, subsequent bias 17 frames. */


extern s32 g_level_frame_count_l00 __attribute__((sda));

extern s32 g_level_frame_count;


/* One-shot delay timer: the first pass stamps the resident block, the second one asks
   the helper twice and stores the sum of the two answers. */
void hero_update_effect_delay_timer_pal(void)
{
    s32 first_delay;
    s32 second_delay;
    s32 biased_delay;
    s32 tick;

    if (g_hero.blink_fired != 0)
        return;
    if (g_hero.blink_range == 0) {
        g_hero.blink_deadline = g_level_frame_count + 25;
        return;
    }
    if (g_level_frame_count_l00 > g_hero.blink_deadline) {
        g_hero.blink_fired = 1;
        first_delay = math_random_int_below(g_hero.blink_range);
        second_delay = math_random_int_below(g_hero.blink_range);
        biased_delay = first_delay + 17;
        tick = g_level_frame_count;
        tick = tick + biased_delay;
        tick = tick + second_delay;
        g_hero.blink_deadline = tick;
    }
}
