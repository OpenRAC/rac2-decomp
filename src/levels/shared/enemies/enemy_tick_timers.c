#include "names.h"
/* Runs every frame for the enemy: counts down its timers, and counts up two frame counters. */
/* func_L18_00428048 (180 bytes; levels 18, 19, 20): the per-frame tick of an object's
   controller block: rearms its timer, steps two countdowns (func_00282978 returns a value;
   declaring the callees void moves the counter into $v0), and hands it on. */
#include "common.h"
#include "structs/moby.h"


extern int g_enemy_timer_threshold __attribute__((sda));
extern int g_enemy_timer_min __attribute__((sda));
extern int g_enemy_timer_max __attribute__((sda));
extern f32 g_enemy_smooth_time __attribute__((sda));

extern int math_random_int_range(int, int);
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern void value_set_and_smooth(char *, char *, int, int, float);

/* Per-frame timer tick for an enemy moby. When the byte at pvars+0x39A is set it clears it and
   re-rolls the countdown at +0x390 if that is below the threshold; it then counts down the
   timers at +0x392 and +0x396, counts up the frame counters at pvars+0x394 and moby+0x96 (the
   latter stops at 0xFFFF), and updates the smoothed value at pvars+0x2C0. */
void enemy_tick_timers(Moby *moby) {
    char *pvars = moby->pvars;

    if (*(u8 *)(pvars + 0x39A) != 0) {
        *(u8 *)(pvars + 0x39A) = 0;
        if (*(s16 *)(pvars + 0x390) < g_enemy_timer_threshold) {
            *(s16 *)(pvars + 0x390) = math_random_int_range(g_enemy_timer_min, g_enemy_timer_max);
        }
    }
    FastDecTimer(pvars + 0x392);
    FastDecTimer(pvars + 0x396);
    *(u16 *)(pvars + 0x394) += 1;
    fast_dec_word_timer(*(void **)(pvars + 0x3A8));
    if (moby->state_time <= 0xFFFE) {
        moby->state_time += 1;
    }
    value_set_and_smooth(moby, pvars + 0x2C0, 1, 1, g_enemy_smooth_time);
}
