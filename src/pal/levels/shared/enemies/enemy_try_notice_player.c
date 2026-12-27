#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
/* enemy_try_notice_player_pal, the PAL copy of enemy_try_notice_player: the same C, with 50 Hz rate constants and the 5/6 scale on g_enemy_timer_reset_value. */
#include "moby_classes.h"
#include "pvars/receiver_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_target_lock_disabled_l18;
extern float g_shot_range_receiver __attribute__((sda));
extern float g_shot_range_default __attribute__((sda));
extern float g_enemy_notice_distance __attribute__((sda));
extern int g_enemy_timer_reset_value __attribute__((sda));
extern u8 g_enemy_notice_data[];
extern void moby_start_or_forward_anim_pal(void *, int, int, float);
extern void STUB_printf(void *, int);
/* Checks whether the player is close enough for the enemy to notice. If so, it starts the alert move and returns 1 (PAL: 50 Hz rates). */
int enemy_try_notice_player_pal(Moby *moby) {
    ReceiverBotVars *vars = moby->pvars;
    float range;
    if (g_target_lock_disabled_l18 || g_hero.move_lock_timer || g_hero.state.current == HERO_STATE_STAND_STILL) return 0;
    range = g_shot_range_receiver;
    switch (moby->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2: /* moby class 3776 */
        if (vec_distance_xy(moby->position, vars->aim.position) < g_enemy_notice_distance && !vars->take_over_timer && !g_target_lock_disabled_l18 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_set_controller_speed_limits(moby, vars->attack_accel * PAL_ACCEL(PER_SEC_SQ(1)), vars->attack_speed * PAL_SPEED(PER_SEC(1)), vars->attack_turn_accel * PAL_ACCEL(DEG_PER_SEC_SQ(1)), vars->attack_turn_speed * PAL_SPEED(DEG_PER_SEC(1)));
            vars->state_timer = PAL_FRAMES(g_enemy_timer_reset_value);
            moby_start_or_forward_anim_pal(moby, 10, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_ATTACKS, -1);
            return 1;
        }
        return 0;
    case 0xED4: /* moby class 3796 */
        range = g_shot_range_default;
    case MOBY_CLASS_RECEIVER_BOT:
        if (vec_distance_xy(moby->position, vars->aim.position) < range && !vars->take_over_timer && !g_target_lock_disabled_l18 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_start_or_forward_anim_pal(moby, 10, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_ATTACKS, -1);
            return 1;
        }
        return 0;
    default:
        STUB_printf(g_enemy_notice_data, moby->oclass);
        return 0;
    }
}
