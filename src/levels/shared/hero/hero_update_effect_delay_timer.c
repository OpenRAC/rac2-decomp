#include "structs/hero.h"
#include "names.h"
/* Tick reads use the real SDA word and its absolute-address alias.
   USA timing: initial delay 30 frames, subsequent bias 20 frames. */



extern s32 g_frame_l00_counter __attribute__((sda));

extern s32 g_frame_l00_counter_absolute;

extern s32 math_random_int_below(s32);

/* One-shot delay timer: the first pass stamps the resident block, the second one asks
   the helper twice and stores the sum of the two answers. */
void hero_update_effect_delay_timer(void)
{
    Hero *b = &g_hero;
    s32 first_delay;
    s32 second_delay;
    s32 biased_delay;
    s32 tick;

    if (b->blink_fired != 0)
        return;
    if (b->blink_range == 0) {
        b->blink_deadline = g_frame_l00_counter_absolute + 30;
        return;
    }
    if (g_frame_l00_counter > b->blink_deadline) {
        b->blink_fired = 1;
        first_delay = math_random_int_below(b->blink_range);
        second_delay = math_random_int_below(b->blink_range);
        biased_delay = first_delay + 20;
        tick = g_frame_l00_counter_absolute;
        tick = tick + biased_delay;
        tick = tick + second_delay;
        b->blink_deadline = tick;
    }
}
