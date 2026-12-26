#include "common.h"
#include "pvars/receiver_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"

extern int g_hero_frozen_flag;
extern Hero g_player_l18_state;
extern float g_shot_range_receiver __attribute__((sda));
extern float g_shot_range_default __attribute__((sda));
extern float g_enemy_notice_distance __attribute__((sda));
extern u16 g_enemy_timer_reset_value __attribute__((sda));
extern u8 g_enemy_notice_data[];
extern float func_00308AD0(void *, void *);
extern void func_003476C8(void *, float, float, float, float);
extern void func_00335668(void *, int, int);
extern void func_002C27F0(void *, int);
/* Checks whether the player is close enough for the enemy to notice. If so, it starts the alert move and returns 1. */
int enemy_try_notice_player(Moby *moby) {
    ReceiverBotVars *state = moby->pvars;
    float range;
    if (g_hero_frozen_flag || g_player_l18_state.move_lock_timer || g_player_l18_state.state.current == HERO_STATE_STAND_STILL) return 0;
    range = g_shot_range_receiver;
    switch (moby->oclass) {
    case 0xEC0 /* moby class 3776 */:
        if (func_00308AD0(moby->position, state->aim.position) < g_enemy_notice_distance && !state->take_over_timer && !g_hero_frozen_flag && g_player_l18_state.state.current != HERO_STATE_STAND_STILL) {
            func_003476C8(moby, state->attack_accel * 0.00027777778f, state->attack_speed * 0.016666668f, state->attack_turn_accel * 0.0000048481374f, state->attack_turn_speed * 0.00029088824f);
            state->state_timer = g_enemy_timer_reset_value;
            moby_start_or_forward_anim(moby, 10, 0, 10.0f);
            func_00335668(moby, 6, -1);
            return 1;
        }
        return 0;
    case 0xED4 /* moby class 3796 */:
        range = g_shot_range_default;
    case MOBY_CLASS_RECEIVER_BOT:
        if (func_00308AD0(moby->position, state->aim.position) < range && !state->take_over_timer && !g_hero_frozen_flag && g_player_l18_state.state.current != HERO_STATE_STAND_STILL) {
            moby_start_or_forward_anim(moby, 10, 0, 10.0f);
            func_00335668(moby, 6, -1);
            return 1;
        }
        return 0;
    default:
        func_002C27F0(g_enemy_notice_data, moby->oclass);
        return 0;
    }
}
