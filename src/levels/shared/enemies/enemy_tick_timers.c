#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
/* Runs every frame for the enemy: counts down its timers, and counts up two frame counters. */
/* enemy_tick_timers (180 bytes; levels 18, 19, 20): the per-frame tick of an object's
   controller block: rearms its timer, steps two countdowns (FastDecTimer returns a value;
   declaring the callees void moves the counter into $v0), and hands it on. */
#include "pvars/receiver_bot.h"
#include "structs/moby.h"

extern int g_enemy_timer_threshold __attribute__((sda));
extern int g_enemy_timer_min __attribute__((sda));
extern int g_enemy_timer_max __attribute__((sda));
extern f32 g_enemy_smooth_time __attribute__((sda));


/* Counts the timers of a walker one frame on. A hit also starts alert_timer again when it is nearly over. */
void enemy_tick_timers(Moby *moby) {
    ReceiverBotVars *pvars = moby->pvars;

    if (pvars->was_hit != 0) {
        pvars->was_hit = 0;
        if (pvars->alert_timer < g_enemy_timer_threshold) {
            pvars->alert_timer = math_random_int_range(g_enemy_timer_min, g_enemy_timer_max);
        }
    }
    FastDecTimer(&pvars->state_timer);
    FastDecTimer(&pvars->take_over_timer);
    pvars->attack_frames++;
    fast_dec_word_timer(pvars->jump_delay);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time += 1;
    }
    joint_turn_set_cheat_scale(moby, &pvars->cheat_turn, 1, 1, g_enemy_smooth_time);
}
