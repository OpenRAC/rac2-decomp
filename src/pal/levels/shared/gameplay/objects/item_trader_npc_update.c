#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "globals/player_stats.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/save.h"

/* UpdateItemTraderNpc_pal, the PAL copy of UpdateItemTraderNpc: the same C, with PAL's text ids,
   the 50 Hz scale on its timers and random periods, and 1.44f on the final speed and blend. */
#include "structs/pad.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/item_trader_npc.h"

#define PRICE (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2])

/* The private data of the object, as far as this file uses it. */

typedef struct L08Thing L08Thing;

extern void mystic_handle_entity_list(L08Thing *);

extern u8 g_cheats[] __attribute__((sda));
extern s32 g_current_game_mode_l08[] __attribute__((sda));

extern void text_print_localized_formatted(int, ...);
extern void STUB_printf(const char *, ...);

/* One 0x100-byte entity of the table at g_moby_pool_start_l08. */
extern Moby *g_moby_pool_start_l08 MACRO_ADDR;

/* Words retail never moves into a delay slot are fields read at an offset from
   an earlier symbol; bare names are loaded by $gp in a slot (docs/build/compiler-notes.md). */
extern PlayerStats g_player_stats __attribute__((sda));
extern u8 g_mystic_state[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l08[] __attribute__((sda));
extern int g_level_frame_count_l08 MACRO_ADDR;
extern int g_saved_entity_count MACRO_ADDR;
extern int g_player_bolts MACRO_ADDR;
extern u8 g_game_flag_table[];
extern int g_mystic_prices[];
extern RequestQueue g_request_queue_l08;
extern char g_str_mystic_debug[];

/* An interaction state machine at byte 0x20: offers an item for its price while
   the quantity at g_player_stats+0x1A covers it, then buys the remaining quantity back
   at 1000 (10000 with the flag at g_player_stats+0xA) each; afterwards aims the head at the hero. */
void UpdateItemTraderNpc_pal(Moby *moby)
{
    float dest[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    ItemTraderNpcVars *data = moby->pvars;
    int n, active;
    float speed, yaw, pitch, angle;
    float blend;

    mystic_handle_entity_list((L08Thing *)moby);
    if (g_current_game_mode_l08[0] == 6) {
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        moby->rot[1] = -3.1415927f;
    } else {
        moby->in_view = 1;
        moby->rot[1] = 0;
        moby->flags &= ~MOBY_HIDDEN;
    }
    if (g_level_frame_count_l08 == 5)
        level_get_saved_count();
    switch (moby->state) {
    case 0:
        if (!g_game_flag_table[PROGRESS_CRYSTALS_RETURNED])
            moby_disable_object_list_flags();
        else if (data->moby_to_delete != -1) {
            DeleteMoby(&g_moby_pool_start_l08[data->moby_to_delete]);
            data->moby_to_delete = -1;
        }
        level_get_saved_count();
        moby_reset_vars_defaults(moby);
        if (g_game_flag_table[PROGRESS_CRYSTALS_RETURNED]) {
            if (g_player_stats.crystals <= 0)
                moby_set_state(moby, 6, -1);
            else
                moby_set_state(moby, 7, -1);
        } else if (g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND]) {
            if (g_player_stats.crystals < (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 4, -1);
        } else
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l08, 0x59)) {
                g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND] = 1;
                req_launch_queued(&g_request_queue_l08);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case MYSTIC_FIRST_SCENE:
        if (g_current_game_mode_l08[0] == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (data->moby_to_delete != -1 && g_current_game_mode_l08[0] == 2) {
            g_moby_pool_start_l08[data->moby_to_delete].flags |= 1;
            g_moby_pool_start_l08[data->moby_to_delete].in_view = 0;
        }
        g_weapon_wheel_slot_seven_l08[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l08[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (data->moby_to_delete != -1) {
                g_moby_pool_start_l08[data->moby_to_delete].flags &= 0xFFFE;
                g_moby_pool_start_l08[data->moby_to_delete].in_view = 1;
            }
            if (g_player_stats.crystals < (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (g_player_stats.crystals >= (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
            moby_set_state(moby, 4, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_YOU_NEED_10_CRYSTALS_TO_REPAIR_THE_SHIP, (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]), -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 4:
        if (g_player_stats.crystals < (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
            moby_set_state(moby, 3, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_10_CRYSTALS_TO_REPAIR_SHIP, (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]), -1);
            level_apply_index_for_key(moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l08, 0x5A);
                g_player_stats.crystals -= PRICE;
                req_launch_queued(&g_request_queue_l08);
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case MYSTIC_TRADE_SCENE:
        if (g_current_game_mode_l08[0] == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (data->moby_to_delete != -1 && g_current_game_mode_l08[0] == 2) {
            DeleteMoby(&g_moby_pool_start_l08[data->moby_to_delete]);
            data->moby_to_delete = -1;
        }
        g_weapon_wheel_slot_seven_l08[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l08[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (moby->group != MOBY_NO_GROUP)
                moby_set_group_command(moby->group, 1);
            g_game_flag_table[PROGRESS_CRYSTALS_RETURNED] = 1;
            moby_restore_object_list_flags();
            STUB_printf(g_str_mystic_debug);
            if (data->moby_to_delete != -1) {
                DeleteMoby(&g_moby_pool_start_l08[data->moby_to_delete]);
                data->moby_to_delete = -1;
            }
            if (data->moby_to_switch_on != -1)
                g_moby_pool_start_l08[data->moby_to_switch_on].command = 1;
            MemcardSave(0, -1);
            if (g_player_stats.crystals <= 0)
                moby_set_state(moby, 6, -1);
            else
                moby_set_state(moby, 7, -1);
        }
        break;
    case MYSTIC_WANTS_CRYSTALS:
        if (g_player_stats.crystals > 0)
            moby_set_state(moby, 7, -1);
        else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            if (!g_saved_entity_count)
                text_print_localized_formatted(TEXT_THERE_ARE_CRYSTALS_REMAINING_IN_THE_DESERT, 0, -1);
            else
                text_print_localized_formatted(TEXT_YOU_NEED_CRYSTALS_TO_TRADE_FOR_BOLTS, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case MYSTIC_BUYS_CRYSTALS:
        if (g_player_stats.crystals <= 0)
            moby_set_state(moby, 6, -1);
        else {
            n = g_player_stats.challenge_mode_count ? 10 : 1;
            if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
                n *= 1000;
                text_print_localized_formatted(TEXT_TRADE_CRYSTALS_FOR_BOLTS, g_player_stats.crystals, g_player_stats.crystals * n, -1);
                level_apply_index_for_key(moby);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    level_get_saved_count();
                    g_player_bolts += g_player_stats.crystals * n;
                    snd_play_from_class_bank(0, 0, moby, math_random_int_range(13, 17));
                    g_player_stats.crystals = 0;
                    hud_show_bolts_for_l00(150);
                    moby_set_state(moby, 8, -1);
                }
            }
        }
        break;
    case 8:
        moby->state_time++;
        if (moby->state_time > 0x7FF8)
            moby->state_time = 0x7FF8;
        if (moby->state_time > 33 && moby->state_time < 75 && moby->state_time % 3 == 0)
            snd_play_from_class_bank(0, 0, moby, math_random_int_range(13, 17));
        if (hero_is_reachable_for_count(moby, 10, 2.5f))
            text_print_localized_formatted(TEXT_THERE_ARE_CRYSTALS_REMAINING_IN_THE_DESERT, g_saved_entity_count, -1);
        else
            moby_set_state(moby, 6, -1);
        break;
    }
    if (moby->state) {
        if (moby->next_seq == 1 && FastDecTimer(&data->timer_11E)) {
            data->timer_11E = FloatToInt((math_random_float_range(1200, 2400) * 5 + 2) * 0.16666667f);
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 8);
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 1)
            anim_start_blended(moby, 1, 0, 8);
    }
    speed = 0.02f;
    blend = 0.3f;
    active = 0;
    if (moby->next_seq == 1) {
        active = 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8 &&
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0],
                                                       g_hero.motion.body_center[1] - moby->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                data->timer_114 = 100;
            else
                fast_dec_word_timer(&data->timer_114);
        } else if (data->timer_114) {
            data->timer_114 = 0;
            qcopy(data->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&data->timer_118)) {
            data->timer_118 = FloatToInt((math_random_float_range(180, 300) * 5 + 2) * 0.16666667f);
            angle = FastAddRotations(moby->rot[2], math_random_float_range(-90, 90) * 0.017453294f);
            pitch = math_random_float_range(0, 30) * 0.017453294f;
            vec_build_spherical_offset(data->look_target, 6, angle, pitch);
            FastVecAdd(data->look_target, data->look_target, moby->position);
        }
        if (data->timer_114) {
            qcopy(dest, g_hero.motion.body_center);
            speed = 0.04f;
            blend = 0.3f;
        } else
            qcopy(dest, data->look_target);
    }
    if (active) {
        qcopy(pos, moby->position);
        pos[2] += 2;
        FastVecSub(delta, dest, pos);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (yaw > 1.5707965f)
            yaw = 1.5707965f;
        else if (yaw < -1.5707965f)
            yaw = -1.5707965f;
        if (pitch > 0.52359885f)
            pitch = 0.52359885f;
        else if (pitch < -0.52359885f)
            pitch = -0.52359885f;
        data->head_turn.goal[1] = pitch;
        data->head_turn.goal[2] = yaw * 0.6f;
        data->neck_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        data->head_turn.scale = 2.75f;
    joint_turn_update(moby, data, 0, speed * 1.44f, blend * 1.44f);
    joint_turn_update(moby, (u8 *)data + 0x80, 1, speed * 1.44f, blend * 1.44f);
}
