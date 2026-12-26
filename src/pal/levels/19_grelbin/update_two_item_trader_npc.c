#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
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
#include "globals/game_flag_table.h"


/* UpdateTwoItemTraderNpc_pal, the PAL copy of UpdateTwoItemTraderNpc: the same C, where the text ids move to 0x132E-0x1334,
   the timers scale to 50 Hz, the two final speeds scale by 1.44, and the price is taken after the movie (states 3
   and 6) instead of at the purchase (states 2 and 5). */
extern int g_game_l19_mode[] __attribute__((sda));
extern u8 g_cheats[] __attribute__((sda));

extern int text_sum_subtitle_lengths(void);
extern void moby_glow_all_same_class(void *);
extern void text_print_localized_formatted(int, ...);
extern int subtitle_request_voice_line(int, int);

extern int g_frame_l19_counter[] __attribute__((sda));
extern int g_glow_state_flags[] __attribute__((sda));
extern u8 *g_moby_l19_array __attribute__((sda));
extern int g_subtitle_total_length[] __attribute__((sda));
extern int g_player_bolts[] __attribute__((sda));
extern u8 g_price_flags[] __attribute__((sda));
extern GameFlagTable g_game_flag_table;
extern u32 g_glow_class_flags;
extern int g_item_l19_price_table[];
extern u8 g_request_l19_queue[];

/* The two prices in the level's table, each with a second value used when the flag is set. */

/* Runs a trader's talk. It offers two purchases, plays a short movie after each, then buys the player's leftover items for bolts. (PAL: 50 Hz timings, price taken after the movie) */
void UpdateTwoItemTraderNpc_pal(Moby *moby)
{
    TwoItemTraderNpcVars *vars = moby->pvars;
    u8 *linked_moby;
    int remaining;

    moby_glow_all_same_class(moby);
    if (g_frame_l19_counter[0] == 5)
        text_sum_subtitle_lengths();
    switch (moby->state) {
    case 0:
        if (game_is_either_mode_two())
            break;
        if (g_glow_class_flags & 0x4000000) {
            moby->flags = (moby->flags & 0xFFBE) | 0x1000;
            moby->collision = moby->pclass->collision;
            if (g_game_flag_table.third) {
                text_sum_subtitle_lengths();
                if (g_player_bolts[9] < 1)
                    moby_set_state(moby, 7, -1);
                else
                    moby_set_state(moby, 8, -1);
            } else if (g_player_bolts[9] < (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]))
                moby_set_state(moby, 4, -1);
            else
                moby_set_state(moby, 5, -1);
            moby_reset_vars_defaults(moby);
        } else if (g_glow_class_flags & 0x1000000) {
            text_sum_subtitle_lengths();
            moby->flags = (moby->flags & 0xFFBE) | 0x1000;
            moby->collision = moby->pclass->collision;
            if (g_player_bolts[9] < (g_price_flags[0xF] ? g_item_l19_price_table[15] : g_item_l19_price_table[14]))
                moby_set_state(moby, 1, -1);
            else
                moby_set_state(moby, 2, -1);
        } else {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
        }
        break;
    case 1:
        if (g_player_bolts[9] >= (g_price_flags[0xF] ? g_item_l19_price_table[15] : g_item_l19_price_table[14]))
            moby_set_state(moby, 2, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(0x132E, (g_price_flags[0xF] ? g_item_l19_price_table[15] : g_item_l19_price_table[14]), -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 2:
        if (g_player_bolts[9] < (g_price_flags[0xF] ? g_item_l19_price_table[15] : g_item_l19_price_table[14]))
            moby_set_state(moby, 1, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(0x132F, (g_price_flags[0xF] ? g_item_l19_price_table[15] : g_item_l19_price_table[14]), -1);
            level_apply_index_for_key(moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(g_request_l19_queue, 0x9A);
                req_launch_queued(g_request_l19_queue);
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        g_glow_state_flags[1] = 1;
        if (g_game_l19_mode[0] == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (vars->linked_moby != -1 && g_game_l19_mode[0] == GAME_MODE_CUTSCENE) {
            linked_moby = g_moby_l19_array;
            *(u16 *)((u8 *)(linked_moby + vars->linked_moby * 0x100) + 0x34) |= 1;
            (linked_moby + vars->linked_moby * 0x100)[0x31] = 0;
        }
        if (!game_is_either_mode_two()) {
            g_glow_state_flags[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xFFFE;
            g_player_bolts[9] -= (g_price_flags[0xF] ? g_item_l19_price_table[15] : g_item_l19_price_table[14]);
            if (moby->group != MOBY_NO_GROUP)
                moby_set_byte_on_group(moby->group, 1);
            if (vars->linked_moby != -1) {
                DeleteMoby(g_moby_l19_array + vars->linked_moby * 0x100);
                vars->linked_moby = -1;
            }
            MemcardSave(0, -1);
            if ((u32)g_player_bolts[9] <= (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]))
                moby_set_state(moby, 4, -1);
            else
                moby_set_state(moby, 5, -1);
        }
        break;
    case 4:
        if (g_player_bolts[9] >= (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]))
            moby_set_state(moby, 5, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(0x1330, (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]), -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 5:
        if (g_player_bolts[9] < (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]))
            moby_set_state(moby, 4, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(0x1331, (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]), -1);
            level_apply_index_for_key(moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(g_request_l19_queue, 0x99);
                req_launch_queued(g_request_l19_queue);
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 6:
        g_glow_state_flags[1] = 1;
        if (g_game_l19_mode[0] == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            g_player_bolts[9] -= (g_price_flags[0xF] ? g_item_l19_price_table[17] : g_item_l19_price_table[16]);
            g_glow_state_flags[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xFFFE;
            if (moby->group != MOBY_NO_GROUP)
                moby_set_byte_on_group(moby->group, 1);
            g_game_flag_table.third = 1;
            msg_box_show_short_text_id(0x1294, -1);
            remaining = 2;
            if (g_game_flag_table.first_084)
                remaining--;
            if (g_game_flag_table.second_086)
                remaining--;
            if (remaining > 0)
                subtitle_request_voice_line(0xA0F, 0x66);
            else
                subtitle_request_voice_line(0xA10, 0x67);
            MemcardSave(0, -1);
            if (g_player_bolts[9] < 1)
                moby_set_state(moby, 7, -1);
            else
                moby_set_state(moby, 8, -1);
        }
        break;
    case 7:
        if (g_player_bolts[9] > 0)
            moby_set_state(moby, 8, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            if (!g_subtitle_total_length[0])
                text_print_localized_formatted(0x1334, 0, -1);
            else
                text_print_localized_formatted(0x1332, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 8:
        if (g_player_bolts[9] < 1)
            moby_set_state(moby, 7, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            if (flag_is_byte_set()) {
                text_print_localized_formatted(0x1333, g_player_bolts[9], g_player_bolts[9] * 30000, -1);
                level_apply_index_for_key(moby);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    text_sum_subtitle_lengths();
                    g_player_bolts[0] += g_player_bolts[9] * 30000;
                    g_player_bolts[9] = 0;
                    module_call_table_handler(PAL_FRAMES(180));
                    snd_play_from_class_bank(0, 0, (char *)moby, math_random_int_range(13, 17));
                    moby_set_state(moby, 9, -1);
                }
            } else {
                text_print_localized_formatted(0x1333, g_player_bolts[9], g_player_bolts[9] * 3000, -1);
                level_apply_index_for_key(moby);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    text_sum_subtitle_lengths();
                    g_player_bolts[0] += g_player_bolts[9] * 3000;
                    g_player_bolts[9] = 0;
                    module_call_table_handler(PAL_FRAMES(180));
                    moby_set_state(moby, 9, -1);
                }
            }
        }
        break;
    case 9:
        moby->state_time++;
        if (moby->state_time > 0x7FF8)
            moby->state_time = 0x7FF8;
        if (moby->state_time > PAL_FRAMES(40) && moby->state_time < PAL_FRAMES(90) && moby->state_time % PAL_FRAMES(4) == 0)
            snd_play_from_class_bank(0, 0, (char *)moby, math_random_int_range(13, 17));
        if (hero_is_reachable_for_count(moby, 10, 2.5f))
            text_print_localized_formatted(0x1334, g_subtitle_total_length[0], -1);
        else
            moby_set_state(moby, 7, -1);
        break;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        vars->unk_70 = 2.75f;
    joint_turn_update(moby, vars, 0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f));
}
