#include "names.h"
/* Runs every frame for the enemy: counts down its timers, and counts up two frame counters. */
/* func_L18_00428048 (180 bytes; levels 18, 19, 20): the per-frame tick of an object's
   controller block: rearms its timer, steps two countdowns (func_00282978 returns a value;
   declaring the callees void moves the counter into $v0), and hands it on. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EnemyTickVars {
    /* 0x00 */ u8 pad_00[0x390];
    /* 0x390 */ s16 unk_390;
    /* 0x392 */ u8 pad_392[0x2];
    /* 0x394 */ u16 unk_394;
    /* 0x396 */ u8 pad_396[0x4];
    /* 0x39A */ u8 unk_39A;
    /* 0x39B */ u8 pad_39B[0xD];
    /* 0x3A8 */ void *unk_3A8;
} EnemyTickVars;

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
    EnemyTickVars *pvars = moby->pvars;

    if (pvars->unk_39A != 0) {
        pvars->unk_39A = 0;
        if (pvars->unk_390 < g_enemy_timer_threshold) {
            pvars->unk_390 = math_random_int_range(g_enemy_timer_min, g_enemy_timer_max);
        }
    }
    FastDecTimer((char *)pvars + 0x392);
    FastDecTimer((char *)pvars + 0x396);
    pvars->unk_394 += 1;
    fast_dec_word_timer(pvars->unk_3A8);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time += 1;
    }
    value_set_and_smooth(moby, (char *)pvars + 0x2C0, 1, 1, g_enemy_smooth_time);
}
