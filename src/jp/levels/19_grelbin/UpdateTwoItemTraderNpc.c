#include "common.h"
#include "enums/text_id_jp.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "enums/cheat.h"
#include "pvars/two_item_trader_npc.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/save.h"

extern void msg_box_show_short_text_id_jp(int first, int second);

extern int g_current_game_mode_l19[] __attribute__((sda));
extern u8 g_cheats[] __attribute__((sda));

extern int text_sum_subtitle_lengths(void);
extern void moby_glow_all_same_class(void *);
extern void text_print_localized_formatted(int, ...);
extern int subtitle_request_voice_line_jp(int, int);

extern int g_level_frame_count_l19[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l19[] __attribute__((sda));
extern Moby *g_moby_pool_start_l19 __attribute__((sda));
extern int g_subtitle_total_length[] __attribute__((sda));
extern int g_player_bolts[] __attribute__((sda));
extern u8 g_price_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern u32 g_glow_class_flags;
extern int g_mystic_prices_l19[];
extern RequestQueue g_request_queue_l19;

/* Runs a trader's talk. It offers two purchases, plays a short movie after each, then buys the player's leftover items for bolts. The price is taken after the movie, as in the PAL release. */
void UpdateTwoItemTraderNpc_jp(Moby *moby)
{
    TwoItemTraderNpcVars *vars = moby->pvars;
    u8 *companion;
    int remaining;

    moby_glow_all_same_class(moby);
    if (g_level_frame_count_l19[0] == 5)
        text_sum_subtitle_lengths();
    switch (moby->state) {
    case 0:
        if (game_is_either_mode_two())
            break;
        if (g_glow_class_flags & 0x4000000) {
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
            if (g_game_flag_table[PROGRESS_MOONSTONES_TRADED]) {
                text_sum_subtitle_lengths();
                if (g_player_bolts[9] < 1)
                    moby_set_state(moby, TRADER_WANTS_MOONSTONES, -1);
                else
                    moby_set_state(moby, TRADER_BUYS_MOONSTONES, -1);
            } else if (g_player_bolts[9] < (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]))
                moby_set_state(moby, TRADER_WANTS_MORE_FOR_SECOND, -1);
            else
                moby_set_state(moby, TRADER_OFFERS_SECOND, -1);
            moby_reset_vars_defaults(moby);
        } else if (g_glow_class_flags & 0x1000000) {
            text_sum_subtitle_lengths();
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
            if (g_player_bolts[9] < (g_price_flags[0xF] ? g_mystic_prices_l19[15] : g_mystic_prices_l19[14]))
                moby_set_state(moby, TRADER_WANTS_MORE_FOR_FIRST, -1);
            else
                moby_set_state(moby, TRADER_OFFERS_FIRST, -1);
        } else {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
        }
        break;
    case TRADER_WANTS_MORE_FOR_FIRST:
        if (g_player_bolts[9] >= (g_price_flags[0xF] ? g_mystic_prices_l19[15] : g_mystic_prices_l19[14]))
            moby_set_state(moby, TRADER_OFFERS_FIRST, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_YOU_NEED_9_MOONSTONES_TO_MOVE_THE_ROCK, (g_price_flags[0xF] ? g_mystic_prices_l19[15] : g_mystic_prices_l19[14]), -1);
            level_apply_index_for_key(moby);
        }
        break;
    case TRADER_OFFERS_FIRST:
        if (g_player_bolts[9] < (g_price_flags[0xF] ? g_mystic_prices_l19[15] : g_mystic_prices_l19[14]))
            moby_set_state(moby, TRADER_WANTS_MORE_FOR_FIRST, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_9_MOONSTONES_TO_MOVE_ROCK, (g_price_flags[0xF] ? g_mystic_prices_l19[15] : g_mystic_prices_l19[14]), -1);
            level_apply_index_for_key(moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l19, 0x9A);
                req_launch_queued(&g_request_queue_l19);
                moby_set_state(moby, TRADER_GIVES_FIRST, -1);
            }
        }
        break;
    case TRADER_GIVES_FIRST:
        g_weapon_wheel_slot_seven_l19[1] = 1;
        if (g_current_game_mode_l19[0] == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (vars->linked_moby != -1 && g_current_game_mode_l19[0] == GAME_MODE_CUTSCENE) {
            companion = g_moby_pool_start_l19;
            *(u16 *)((u8 *)(companion + vars->linked_moby * 0x100) + 0x34) |= 1;
            (companion + vars->linked_moby * 0x100)[0x31] = 0;
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l19[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            g_player_bolts[9] -= (g_price_flags[0xF] ? g_mystic_prices_l19[15] : g_mystic_prices_l19[14]);
            if (moby->group != MOBY_NO_GROUP)
                moby_set_group_command(moby->group, 1);
            if (vars->linked_moby != -1) {
                DeleteMoby(&g_moby_pool_start_l19[vars->linked_moby]);
                vars->linked_moby = -1;
            }
            MemcardSave(0, -1);
            if ((u32)g_player_bolts[9] <= (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]))
                moby_set_state(moby, TRADER_WANTS_MORE_FOR_SECOND, -1);
            else
                moby_set_state(moby, TRADER_OFFERS_SECOND, -1);
        }
        break;
    case TRADER_WANTS_MORE_FOR_SECOND:
        if (g_player_bolts[9] >= (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]))
            moby_set_state(moby, TRADER_OFFERS_SECOND, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_YOU_NEED_16_MOONSTONES_FOR_THE_HYPNOMATIC_PART, (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]), -1);
            level_apply_index_for_key(moby);
        }
        break;
    case TRADER_OFFERS_SECOND:
        if (g_player_bolts[9] < (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]))
            moby_set_state(moby, TRADER_WANTS_MORE_FOR_SECOND, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_16_MOONSTONES_FOR_HYPNOMATIC_PART, (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]), -1);
            level_apply_index_for_key(moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l19, 0x99);
                req_launch_queued(&g_request_queue_l19);
                moby_set_state(moby, TRADER_GIVES_SECOND, -1);
            }
        }
        break;
    case TRADER_GIVES_SECOND:
        g_weapon_wheel_slot_seven_l19[1] = 1;
        if (g_current_game_mode_l19[0] == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_player_bolts[9] -= (g_price_flags[0xF] ? g_mystic_prices_l19[17] : g_mystic_prices_l19[16]);
            g_weapon_wheel_slot_seven_l19[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (moby->group != MOBY_NO_GROUP)
                moby_set_group_command(moby->group, 1);
            g_game_flag_table[PROGRESS_MOONSTONES_TRADED] = 1;
            msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_HYPNOMATIC_PART_1294, -1);
            remaining = 2;
            if (g_game_flag_table[PROGRESS_DISTRIBUTION_FACILITY_SEARCHED])
                remaining--;
            if (g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN])
                remaining--;
            if (remaining > 0)
                subtitle_request_voice_line_jp(0xA0F, 0x66);
            else
                subtitle_request_voice_line_jp(0xA10, 0x67);
            MemcardSave(0, -1);
            if (g_player_bolts[9] < 1)
                moby_set_state(moby, TRADER_WANTS_MOONSTONES, -1);
            else
                moby_set_state(moby, TRADER_BUYS_MOONSTONES, -1);
        }
        break;
    case TRADER_WANTS_MOONSTONES:
        if (g_player_bolts[9] > 0)
            moby_set_state(moby, TRADER_BUYS_MOONSTONES, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            if (!g_subtitle_total_length[0])
                text_print_localized_formatted(TEXT_THERE_ARE_MOONSTONES_REMAINING, 0, -1);
            else
                text_print_localized_formatted(TEXT_YOU_NEED_MOONSTONES_TO_TRADE_FOR_BOLTS, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case TRADER_BUYS_MOONSTONES:
        if (g_player_bolts[9] < 1)
            moby_set_state(moby, TRADER_WANTS_MOONSTONES, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            if (is_challenge_mode()) {
                text_print_localized_formatted(TEXT_TRADE_MOONSTONES_FOR_BOLTS, g_player_bolts[9], g_player_bolts[9] * 30000, -1);
                level_apply_index_for_key(moby);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    text_sum_subtitle_lengths();
                    g_player_bolts[0] += g_player_bolts[9] * 30000;
                    g_player_bolts[9] = 0;
                    hud_show_bolts_for_l00(180);
                    snd_play_from_class_bank(0, 0, moby, math_random_int_range(13, 17));
                    moby_set_state(moby, TRADER_HAS_PAID, -1);
                }
            } else {
                text_print_localized_formatted(TEXT_TRADE_MOONSTONES_FOR_BOLTS, g_player_bolts[9], g_player_bolts[9] * 3000, -1);
                level_apply_index_for_key(moby);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    text_sum_subtitle_lengths();
                    g_player_bolts[0] += g_player_bolts[9] * 3000;
                    g_player_bolts[9] = 0;
                    hud_show_bolts_for_l00(180);
                    moby_set_state(moby, TRADER_HAS_PAID, -1);
                }
            }
        }
        break;
    case TRADER_HAS_PAID:
        moby->state_time++;
        if (moby->state_time > 0x7FF8)
            moby->state_time = 0x7FF8;
        if (moby->state_time > 40 && moby->state_time < 90 && moby->state_time % 4 == 0)
            snd_play_from_class_bank(0, 0, moby, math_random_int_range(13, 17));
        if (hero_is_reachable_for_count(moby, 10, 2.5f))
            text_print_localized_formatted(TEXT_THERE_ARE_MOONSTONES_REMAINING, g_subtitle_total_length[0], -1);
        else
            moby_set_state(moby, TRADER_WANTS_MOONSTONES, -1);
        break;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        vars->unk_70 = 2.75f;
    joint_turn_update(moby, vars, 0, 0.02f, 0.3f);
}
