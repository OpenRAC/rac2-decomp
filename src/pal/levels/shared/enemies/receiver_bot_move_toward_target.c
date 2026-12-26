#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
extern u8 *g_moby_l18_table MACRO_ADDR;
extern int g_moby_l18_table_base __attribute__((sda));
extern int g_enemy_timer_reset_value __attribute__((sda));
extern int g_receiver_wander_timer __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void add_vectors(void *, void *, void *);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern void enemy_update_wander_heading_pal(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern int ref_L18_00428AE8_01(void *, int);
extern int moby_set_path(void *, int, int);
extern int moby_toggle_anim_helper(void *);
extern void moby_start_or_forward_anim_pal(void *, int, int, float);
extern void moby_set_state(void *, int, int);
extern int enemy_try_notice_player_pal(void *);
extern int func_001163B0(void);
extern void SetDeathBits_pal(void *, int, int);
/* func_PAL_L18_0042D7E0, the PAL copy of func_L18_00428AE8: the same C, with both reloads of the timer
   scaled to 50 Hz. */
/* Moves the receiver bot toward its target or wanders: turns, steps, switches between idle and shooting states, and updates its linked object (PAL: 50 Hz timers). */
void receiver_bot_move_toward_target_pal(Moby *moby) {
    float dir[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    ReceiverBotVars *vars = moby->pvars;
    float saved_turn_limit, saved_speed_scale;
    int link_index = vars->carrier_slot;
    if (link_index != -1) {
        Moby *link_moby = ((link_index << 8) + g_moby_l18_table_base);
        if (link_moby->oclass == 0x114D && link_moby->state != MOBY_FREE && link_moby->state != MOBY_DELETED)
            link_moby->collision = 0;
    }
    if (moby->behavior == RECEIVER_BOT_STEPS_OUT) {
        vec_scale_to_length(dir, g_moby_l18_table + (vars->carrier_slot<<8) + 0xC0, 5.0f);
        add_vectors(point, dir, g_moby_l18_table + (vars->carrier_slot<<8) + 0x10);
        dir[2] = moby->position[2];
        vars->move.max_speed *= 10.0f;
        vars->move.accel *= 10.0f;
        saved_turn_limit = vars->move.max_slope;
        saved_speed_scale = vars->move.max_step_down;
        vars->move.max_slope = 3.1415927f;
        vars->move.max_step_down = 0.5f;
        moby_l01_turn_toward_target_pal(moby,dir);
        vars->move.max_speed *= 0.1f;
        vars->move.accel *= 0.1f;
        vars->move.max_slope = saved_turn_limit;
        vars->move.max_step_down = saved_speed_scale;
        goto restore;
    } else {
        if (vars->path != -1) {
            if (ref_L18_00428AE8_01(moby, vars->path)) {
                switch (moby->behavior) {
                case RECEIVER_BOT_COMES:
                    if (vars->wake_flags & 2) vars->wake_flags = 0;
                    moby_set_path(moby, vars->fight_path, -1);
                    vars->state_timer = (g_enemy_timer_reset_value * 5 + 2) / 6;
                    moby_start_or_forward_anim_pal(moby,2,0,10.0f);
                    moby_set_state(moby,RECEIVER_BOT_MOVES,RECEIVER_BOT_FIGHTS);
                    break;
                case RECEIVER_BOT_FIGHTS:
                    if (moby_toggle_anim_helper(moby)) {
                        vars->state_timer = (g_enemy_timer_reset_value * 5 + 2) / 6;
                        moby_start_or_forward_anim_pal(moby,2,0,10.0f);
                        moby_set_state(moby,RECEIVER_BOT_MOVES,RECEIVER_BOT_FIGHTS);
                    }
                    if (moby->oclass != 0xEC0 /* moby class 3776 */) enemy_try_notice_player_pal(moby);
                    break;
                case RECEIVER_BOT_SLEEPS:
                    moby_toggle_anim_helper(moby);
                    if (moby->anim_flags & MOBY_ANIM_ENDED) {
                        moby_start_or_forward_anim_pal(moby,func_001163B0() & 1,0,10.0f);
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
            if (moby->state == moby->behavior) moby_l01_turn_toward_target_pal(moby,&vars->aim);
            else {
                moby_turn_toward_target_and_step_pal(moby,vars->aim.position,0.0f);
                enemy_try_notice_player_pal(moby);
            }
        } else {
wander:
            enemy_update_wander_heading_pal(moby,&vars->wander,&vars->move);
            if (vars->state_timer == 0) {
                vars->state_timer = (g_receiver_wander_timer * 5 + 2) / 6;
                moby_start_or_forward_anim_pal(moby,func_001163B0() & 1,0,10.0f);
                moby_set_state(moby,RECEIVER_BOT_STANDS,-1);
            }
        }
        if (moby->position[2] < vars->reaction.min_height) {
            SetDeathBits_pal(moby,0,3);
            moby_set_state(moby,RECEIVER_BOT_EXPLODES,RECEIVER_BOT_ENDS);
        }
restore:
        { int link_index2 = vars->carrier_slot;
        if (link_index2 != -1) {
            Moby *link_moby = ((link_index2 << 8) + g_moby_l18_table_base);
            if (link_moby->oclass == 0x114D && link_moby->state != MOBY_FREE && link_moby->state != MOBY_DELETED)
                link_moby->collision = *(int *)((int)((u8 *)link_moby->pclass)+0x10);
        } }
    }
}
