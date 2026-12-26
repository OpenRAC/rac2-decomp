#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
extern u8 *g_moby_l18_table MACRO_ADDR;
extern int g_moby_l18_table_base __attribute__((sda));
extern u16 g_enemy_timer_reset_value __attribute__((sda));
extern u16 g_receiver_wander_timer __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void add_vectors(void *, void *, void *);
extern int moby_l01_turn_toward_target(void *, void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern void enemy_update_wander_heading(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern int ref_L18_00428AE8_01(void *, int);
extern int moby_set_path(void *, int, int);
extern int moby_toggle_anim_helper(void *);
extern void moby_start_or_forward_anim(void *, int, int, float);
extern void moby_set_state(void *, int, int);
extern int enemy_try_notice_player(void *);
extern int func_001163B0(void);
extern void SetDeathBits(void *, int, int);
/* Moves the enemy each frame: it heads for its target or wanders when it has none, and drops into its fall state if it sinks too low. It also holds a linked helper object still while it does this. */
void receiver_bot_move_toward_target(Moby *moby) {
    float scaled_vec[4] __attribute__((aligned(16)));
    float aim_vec[4] __attribute__((aligned(16)));
    ReceiverBotVars *vars = moby->pvars;
    float saved_limit, saved_rate;
    int helper_index = vars->carrier_slot;
    if (helper_index != -1) {
        Moby *helper = ((helper_index << 8) + g_moby_l18_table_base);
        if (helper->oclass == 0x114D /* moby class 4429 */ && helper->state != MOBY_FREE && helper->state != MOBY_DELETED)
            helper->collision = 0;
    }
    if (moby->behavior == RECEIVER_BOT_STEPS_OUT) {
        vec_scale_to_length(scaled_vec, g_moby_l18_table + (vars->carrier_slot<<8) + 0xC0, 5.0f);
        add_vectors(aim_vec, scaled_vec, g_moby_l18_table + (vars->carrier_slot<<8) + 0x10);
        scaled_vec[2] = moby->position[2];
        vars->move.max_speed *= 10.0f;
        vars->move.accel *= 10.0f;
        saved_limit = vars->move.max_slope;
        saved_rate = vars->move.max_step_down;
        vars->move.max_slope = 3.1415927f;
        vars->move.max_step_down = 0.5f;
        moby_l01_turn_toward_target(moby,scaled_vec);
        vars->move.max_speed *= 0.1f;
        vars->move.accel *= 0.1f;
        vars->move.max_slope = saved_limit;
        vars->move.max_step_down = saved_rate;
        goto restore;
    } else {
        if (vars->path != -1) {
            if (ref_L18_00428AE8_01(moby, vars->path)) {
                switch (moby->behavior) {
                case RECEIVER_BOT_COMES:
                    if (vars->wake_flags & 2) vars->wake_flags = 0;
                    moby_set_path(moby, vars->fight_path, -1);
                    vars->state_timer = g_enemy_timer_reset_value;
                    moby_start_or_forward_anim(moby,2,0,10.0f);
                    moby_set_state(moby,RECEIVER_BOT_MOVES,RECEIVER_BOT_FIGHTS);
                    break;
                case RECEIVER_BOT_FIGHTS:
                    if (moby_toggle_anim_helper(moby)) {
                        vars->state_timer = g_enemy_timer_reset_value;
                        moby_start_or_forward_anim(moby,2,0,10.0f);
                        moby_set_state(moby,RECEIVER_BOT_MOVES,RECEIVER_BOT_FIGHTS);
                    }
                    if (moby->oclass != 0xEC0 /* moby class 3776 */) enemy_try_notice_player(moby);
                    break;
                case RECEIVER_BOT_SLEEPS:
                    moby_toggle_anim_helper(moby);
                    if (moby->anim_flags & MOBY_ANIM_ENDED) {
                        moby_start_or_forward_anim(moby,func_001163B0() & 1,0,10.0f);
                        moby_set_state(moby,RECEIVER_BOT_STANDS,-1);
                    }
                    break;
                }
            }
                if (moby->oclass == 0xEC0 /* moby class 3776 */ && (unsigned)(moby->behavior-5) < 2) {
                    if (vec_distance_xy(moby->position, vars->aim.moby->position) < vars->stop_distance) {
                        vars->path = -1;
                        moby_set_state(moby,RECEIVER_BOT_MOVES,RECEIVER_BOT_FIGHTS);
                    }
                }
                goto restore;

        } else if (moby->behavior == RECEIVER_BOT_FIGHTS) {
            if (moby->state == moby->behavior) moby_l01_turn_toward_target(moby,&vars->aim);
            else {
                moby_turn_toward_target_and_step(moby,vars->aim.position,0.0f);
                enemy_try_notice_player(moby);
            }
        } else {
wander:
            enemy_update_wander_heading(moby,&vars->wander,&vars->move);
            if (vars->state_timer == 0) {
                vars->state_timer = g_receiver_wander_timer;
                moby_start_or_forward_anim(moby,func_001163B0() & 1,0,10.0f);
                moby_set_state(moby,RECEIVER_BOT_STANDS,-1);
            }
        }
        if (moby->position[2] < vars->reaction.min_height) {
            SetDeathBits(moby,0,3);
            moby_set_state(moby,RECEIVER_BOT_EXPLODES,RECEIVER_BOT_ENDS);
        }
restore:
        { int helper_index2 = vars->carrier_slot;
        if (helper_index2 != -1) {
            Moby *helper = ((helper_index2 << 8) + g_moby_l18_table_base);
            if (helper->oclass == 0x114D /* moby class 4429 */ && helper->state != MOBY_FREE && helper->state != MOBY_DELETED)
                helper->collision = *(int *)((int)((u8 *)helper->pclass)+0x10);
        } }
    }
}
