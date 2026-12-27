#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/receiver_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"

extern int g_target_lock_disabled_l18;
extern float g_shot_range_receiver __attribute__((sda));
extern float g_shot_range_default __attribute__((sda));
extern float g_enemy_notice_distance __attribute__((sda));
extern u16 g_enemy_timer_reset_value __attribute__((sda));
extern u8 g_enemy_notice_data[];
extern void STUB_printf(void *, int);
/* Checks whether the player is close enough for the enemy to notice. If so, it starts the alert move and returns 1. */
int enemy_try_notice_player(Moby *moby) {
    ReceiverBotVars *state = moby->pvars;
    float range;
    if (g_target_lock_disabled_l18 || g_hero.move_lock_timer || g_hero.state.current == HERO_STATE_STAND_STILL) return 0;
    range = g_shot_range_receiver;
    switch (moby->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2:
        if (vec_distance_xy(moby->position, state->aim.position) < g_enemy_notice_distance && !state->take_over_timer && !g_target_lock_disabled_l18 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_set_controller_speed_limits(moby, state->attack_accel * PER_SEC_SQ(1), state->attack_speed * PER_SEC(1), state->attack_turn_accel * DEG_PER_SEC_SQ(1), state->attack_turn_speed * DEG_PER_SEC(1));
            state->state_timer = g_enemy_timer_reset_value;
            moby_start_or_forward_anim(moby, 10, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_ATTACKS, -1);
            return 1;
        }
        return 0;
    case 0xED4 /* moby class 3796 */:
        range = g_shot_range_default;
    case MOBY_CLASS_RECEIVER_BOT:
        if (vec_distance_xy(moby->position, state->aim.position) < range && !state->take_over_timer && !g_target_lock_disabled_l18 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_start_or_forward_anim(moby, 10, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_ATTACKS, -1);
            return 1;
        }
        return 0;
    default:
        STUB_printf(g_enemy_notice_data, moby->oclass);
        return 0;
    }
}
