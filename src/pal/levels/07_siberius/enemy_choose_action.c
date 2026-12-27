#include "common.h"
#include "pal_frames.h"
/* enemy_choose_action_pal, the PAL copy of enemy_choose_action: the same C, where the two delays
 * each arm stores take PAL's 50 Hz scale. Those stores use struct members: as a fixed scalar
 * cannot alias a member, the scheduler moves each arm's second load above its first store. */
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "pvars/siberius_boss.h"

extern void *group_pick_random_active_entity(s32 a0);
extern s32 g_boss_joint_attack_delay_frames_l07 __attribute__((sda));
extern s32 g_boss_beam_attack_delay_frames_l07 __attribute__((sda));
extern s32 g_boss_bomb_attack_delay_frames_l07 __attribute__((sda));
extern s32 g_boss_joint_attack_timer_frames_l07 __attribute__((sda));
extern s32 g_boss_beam_attack_timer_frames_l07 __attribute__((sda));
extern s32 g_boss_bomb_attack_timer_frames_l07 __attribute__((sda));

/* Picks the enemy's next action from its current phase and a random roll, and sets up the timer and handlers for it. Returns the chosen action number (PAL: 50 Hz timings). */
s32 enemy_choose_action_pal(Moby *moby) {
    s32 one = 1;
    SiberiusBossVars *vars;
    s32 action;
    s32 phase;
    s32 roll;

    vars = moby->pvars;
    phase = vars->tier;
    action = 7;
    if (phase != one) {
        action = 7;
        if (phase < 2) {
            if (phase != 0) {
                goto state_default;
            }
        } else {
            goto state_default;
        }
        goto dispatch;
    }

    one = math_random_int_below(0xFF) & 1;
    phase = 6;
    if (one != 0) {
        action = phase;
    }
    goto dispatch;

state_default:
    roll = math_random_int_below(vars->tier + 1);
    switch (roll) {
    case 0:
        action = 7;
        break;
    case 1:
        action = 6;
        break;
    case 2:
        if (vars->shots_left != 0) {
            action = 8;
            math_step_int_toward_target(&vars->shots_left, 0, 1);
        } else {
            s32 mode = 2;

            action = 6;
            roll = math_random_int_below(mode);
            phase = 7;
            if (roll != 0) {
                action = phase;
            }
        }
        break;
    case 3:
        action = 9;
        break;
    }

dispatch:
    switch (action) {
    case 7:
        vars->handler_a = PAL_FRAMES(g_boss_beam_attack_delay_frames_l07);
        vars->length = PAL_FRAMES(g_boss_beam_attack_timer_frames_l07);
        vars->wait_frames = math_random_int_range(3, 5);
        break;
    case 6:
        vars->handler_a = PAL_FRAMES(g_boss_joint_attack_delay_frames_l07);
        vars->length = PAL_FRAMES(g_boss_joint_attack_timer_frames_l07);
        vars->wait_frames = math_random_int_range(2, 3);
        break;
    case 8:
        vars->wait_frames = 1;
        vars->group_size = group_pick_random_active_entity(vars->group_180);
        break;
    case 9:
        vars->handler_a = PAL_FRAMES(g_boss_bomb_attack_delay_frames_l07);
        vars->length = PAL_FRAMES(g_boss_bomb_attack_timer_frames_l07);
        vars->wait_frames = math_random_int_range(1, 3);
        break;
    }
    return action;
}
