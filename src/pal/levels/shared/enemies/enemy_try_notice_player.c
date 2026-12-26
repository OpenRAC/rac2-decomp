#include "common.h"
/* func_PAL_L18_0042CD70, the PAL copy of func_L18_00428138: the same C, with 50 Hz rate constants and the 5/6 scale on D_L18_001B1240. */
#include "pvars/receiver_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_hero_frozen_flag;
extern Hero g_player_l18_state;
extern float g_shot_range_receiver __attribute__((sda));
extern float g_shot_range_default __attribute__((sda));
extern float g_enemy_notice_distance __attribute__((sda));
extern int g_enemy_timer_reset_value __attribute__((sda));
extern u8 g_enemy_notice_data[];
extern float func_00308AD0(void *, void *);
extern void func_003476C8(void *, float, float, float, float);
extern void moby_start_or_forward_anim_pal(void *, int, int, float);
extern void func_00335668(void *, int, int);
extern void func_002C27F0(void *, int);
/* Checks whether the player is close enough for the enemy to notice. If so, it starts the alert move and returns 1 (PAL: 50 Hz rates). */
int enemy_try_notice_player_pal(Moby *moby) {
    ReceiverBotVars *vars = moby->pvars;
    float range;
    if (g_hero_frozen_flag || g_player_l18_state.move_lock_timer || g_player_l18_state.state.current == HERO_STATE_STAND_STILL) return 0;
    range = g_shot_range_receiver;
    switch (moby->oclass) {
    case 0xEC0: /* moby class 3776 */
        if (func_00308AD0(moby->position, vars->aim.position) < g_enemy_notice_distance && !vars->take_over_timer && !g_hero_frozen_flag && g_player_l18_state.state.current != HERO_STATE_STAND_STILL) {
            func_003476C8(moby, vars->attack_accel * 0.00040000002f, vars->attack_speed * 0.020000001f, vars->attack_turn_accel * 6.981318e-06f, vars->attack_turn_speed * 0.0003490659f);
            vars->state_timer = (g_enemy_timer_reset_value * 5 + 2) / 6;
            moby_start_or_forward_anim_pal(moby, 10, 0, 10.0f);
            func_00335668(moby, 6, -1);
            return 1;
        }
        return 0;
    case 0xED4: /* moby class 3796 */
        range = g_shot_range_default;
    case MOBY_CLASS_RECEIVER_BOT:
        if (func_00308AD0(moby->position, vars->aim.position) < range && !vars->take_over_timer && !g_hero_frozen_flag && g_player_l18_state.state.current != HERO_STATE_STAND_STILL) {
            moby_start_or_forward_anim_pal(moby, 10, 0, 10.0f);
            func_00335668(moby, 6, -1);
            return 1;
        }
        return 0;
    default:
        func_002C27F0(g_enemy_notice_data, moby->oclass);
        return 0;
    }
}
