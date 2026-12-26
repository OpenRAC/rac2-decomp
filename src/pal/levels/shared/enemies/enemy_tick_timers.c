#include "include_asm.h"

#include "common.h"
#include "pvars/receiver_bot.h"
#include "structs/moby.h"

extern int g_enemy_timer_threshold __attribute__((sda));
extern int g_enemy_timer_min __attribute__((sda));
extern int g_enemy_timer_max __attribute__((sda));
extern f32 g_enemy_smooth_time __attribute__((sda));
extern int math_random_int_range(int, int);
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern void value_set_and_smooth_pal(char *, char *, int, int, float);

/* Runs every frame for the enemy: counts down its timers, and counts up two frame counters (PAL: 50 Hz timings). */
void enemy_tick_timers_pal(Moby *moby) {
    ReceiverBotVars *vars = moby->pvars;

    if (vars->was_hit != 0) {
        vars->was_hit = 0;
        if (vars->alert_timer < ((s32)(g_enemy_timer_threshold) * 5 + 2) / 6) {
            vars->alert_timer = ((s32)(math_random_int_range(g_enemy_timer_min, g_enemy_timer_max)) * 5 + 2) / 6;
        }
    }
    FastDecTimer(&vars->state_timer);
    FastDecTimer(&vars->take_over_timer);
    *(u16 *)vars->stuck_frames += 1;
    fast_dec_word_timer((void *)vars->jump_delay);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time += 1;
    }
    value_set_and_smooth_pal(moby, vars->look, 1, 1, g_enemy_smooth_time);
}
