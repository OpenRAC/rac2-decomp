#include "common.h"
#include "enums/text_id_pal.h"
#include "missions.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/checkpoint.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/text.h"
#include "game/save.h"
#include "globals/scene_played_bits.h"
#include "structs/hero.h"
#include "pvars/dobbo_paid_offer_npc.h"

extern MobyStates g_level_state_mobys_l09;

extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_dobbo_setting_flag_a[];
extern u8 g_dobbo_setting_flag_b[];
extern ScenePlayedBits g_scene_played_bits;
extern u8 g_saved_mission_flags[];
extern char g_str_dobbo_setting_a[], g_str_dobbo_setting_b[], g_str_dobbo_setting_c[], g_str_dobbo_setting_d[], g_str_dobbo_setting_e[], g_str_dobbo_setting_f[], g_str_dobbo_setting_g[], g_str_dobbo_setting_h[];
extern RequestQueue g_request_queue_l09;
extern int g_player_bolts SDATA(D_001A79F8);
extern int g_current_map_index SDATA(D_001A79F0);
extern Cuboid *g_cuboids_l09 SDATA(D_L09_001B294C);
extern int g_current_game_mode_l09[] __attribute__((sda));
extern int g_weapon_wheel_slot_six_l09[] __attribute__((sda));
extern int g_dobbo_prices[];
extern int g_dobbo_currency_limit_low, g_dobbo_currency_limit_high;
extern void STUB_printf(char *, ...);
extern void hero_reset_position_and_direction_pal(char *, char *, int, int);
extern void game_set_slowdown_factor_pal(void);
extern void snd_play_indexed_pal(int);

/* Per-frame update of the bolt-trading character (moby class 3600): it talks to the hero, offers a deal for bolts, and takes the payment when he accepts. */
void UpdateDobboPaidOfferNpc_pal(Moby *obj)
{
    DobboPaidOfferNpcVars *vars = obj->pvars;
    char *entry;
    int startCurrency;
    int offerCurrency;
    int currency;
    int balance;
    int remaining;

    switch (obj->state) {
    case 0:
        if (g_item_owned_flags[0xDA]) {
            moby_set_state(obj, OFFER_NPC_IS_DONE, -1);
            break;
        }
        if (g_scene_played_bits.flags_060 & 1) {
            STUB_printf(g_str_dobbo_setting_a);
            startCurrency = g_player_bolts;
            if (g_item_owned_flags[0x197]) {
                if (startCurrency < g_dobbo_currency_limit_high)
                    goto start_six;
                else
                    moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, 1);
            } else {
                if (startCurrency < g_dobbo_currency_limit_low) {
                start_six:
                    moby_set_state(obj, OFFER_NPC_WANTS_MORE_BOLTS, 1);
                } else
                    moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, 1);
            }
        } else if (g_scene_played_bits.state < 0) {
            STUB_printf(g_str_dobbo_setting_b);
            if (g_dobbo_setting_flag_a[0]) {
                obj->update_dist = 0xff;
                STUB_printf(g_str_dobbo_setting_c);
                moby_set_state(obj, OFFER_NPC_WAITS_TO_MEET_AGAIN, 1);
            } else {
                obj->update_dist = 0xff;
                STUB_printf(g_str_dobbo_setting_d);
                moby_set_state(obj, OFFER_NPC_WAITS_FOR_ITEM, 0);
            }
        } else {
            STUB_printf(g_str_dobbo_setting_e);
            moby_set_state(obj, OFFER_NPC_WAITS_TO_MEET, 0);
        }
        moby_reset_vars_defaults(obj);
        break;
    case OFFER_NPC_WAITS_TO_MEET:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            STUB_printf(g_str_dobbo_setting_f);
            if (req_push_queue(&g_request_queue_l09, 0x5f)) {
                level_apply_index_for_key(obj);
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, OFFER_NPC_FIRST_SCENE, -1);
            }
        }
        break;
    case OFFER_NPC_FIRST_SCENE:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09[0] == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two())
            break;
        g_weapon_wheel_slot_six_l09[2] = 0;
        if (vars->cuboid != -1) {
            entry = g_cuboids_l09;
            entry += vars->cuboid << 7;
            hero_reset_position_and_direction_pal(entry + 0x30, entry + 0x70, 0, 1);
        }
        obj->in_view = 1;
        obj->flags &= ~MOBY_HIDDEN;
        moby_set_state(obj, OFFER_NPC_WAITS_FOR_ITEM, -1);
        break;
    case OFFER_NPC_WAITS_FOR_ITEM:
        obj->update_dist = 0xff;
        if (moby_is_switched_on(obj)) {
            g_dobbo_setting_flag_a[0] = 1;
            moby_set_state(obj, OFFER_NPC_WAITS_TO_MEET_AGAIN, 1);
        }
        break;
    case OFFER_NPC_WAITS_TO_MEET_AGAIN:
        obj->update_dist = 0xff;
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            STUB_printf(g_str_dobbo_setting_g);
            if (req_push_queue(&g_request_queue_l09, 0x60)) {
                req_launch_queued(&g_request_queue_l09);
                game_set_slowdown_factor_pal();
                moby_set_state(obj, OFFER_NPC_SECOND_SCENE, -1);
            }
        }
        break;
    case OFFER_NPC_SECOND_SCENE:
        obj->update_dist = 0x40;
        if (g_current_game_mode_l09[0] == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (game_is_either_mode_two())
            break;
        g_weapon_wheel_slot_six_l09[2] = 0;
        if (vars->cuboid != -1) {
            entry = g_cuboids_l09;
            entry += vars->cuboid << 7;
            hero_reset_position_and_direction_pal(entry + 0x30, entry + 0x70, 0, 1);
        }
        obj->in_view = 1;
        *(u16 *)((u8 *)obj + 0x34) &= 0xfffe;
        g_dobbo_setting_flag_b[0] = 1;
        offerCurrency = g_player_bolts;
        if (g_item_owned_flags[0x197]) {
            if (offerCurrency < g_dobbo_currency_limit_high)
                goto offer_six;
            else
                moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, -1);
        } else {
            if (offerCurrency < g_dobbo_currency_limit_low) {
            offer_six:
                moby_set_state(obj, OFFER_NPC_WANTS_MORE_BOLTS, -1);
            } else
                moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, -1);
        }
        break;
    case OFFER_NPC_WANTS_MORE_BOLTS:
        currency = g_player_bolts;
        if (g_item_owned_flags[0x197]) {
            if (g_dobbo_prices[5] < currency)
                goto change_seven;
        } else {
            if (g_dobbo_prices[4] < currency) {
            change_seven:
                moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_TO_USE_THE_CORE_TERMINAL, g_item_owned_flags[0x197] ? g_dobbo_prices[5] : g_dobbo_prices[4], -1);
            level_apply_index_for_key(obj);
        }
        break;
    case OFFER_NPC_OFFERS_ITEM:
        currency = g_player_bolts;
        if (g_item_owned_flags[0x197]) {
            if (currency < g_dobbo_prices[5])
                goto change_six;
        } else {
            if (currency < g_dobbo_prices[4]) {
            change_six:
                moby_set_state(obj, OFFER_NPC_WANTS_MORE_BOLTS, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_USE_CORE_TERMINAL_FOR_BOLTS, g_item_owned_flags[0x197] ? g_dobbo_prices[5] : g_dobbo_prices[4], -1);
            level_apply_index_for_key(obj);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l09, 10)) {
                STUB_printf(g_str_dobbo_setting_h);
                balance = g_player_bolts;
                if (g_item_owned_flags[0x197])
                    remaining = balance - g_dobbo_prices[5];
                else
                    remaining = balance - g_dobbo_prices[4];
                g_player_bolts = remaining;
                req_push_queue(&g_request_queue_l09, 0x61);
                req_push_queue(&g_request_queue_l09, 0x62);
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, OFFER_NPC_SELLS_ITEM, -1);
            }
        }
        break;
    case OFFER_NPC_SELLS_ITEM:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09[0] == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two())
            break;
        g_weapon_wheel_slot_six_l09[2] = 0;
        obj->in_view = 1;
        obj->flags &= ~MOBY_HIDDEN;
        level_set_visited(10);
        snd_play_indexed_pal(10);
        moby_set_state(obj, OFFER_NPC_IS_DONE, -1);
        save_moby_bytes(&obj->state, 1, obj, 1, &g_level_state_mobys_l09);
        if (obj->mission != MISSION_NONE) {
            if (!MISSION_IS_DONE(obj->mission))
                mission_set_done(obj->mission);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        } else
            MemcardSave(0, -1);
        break;
    }
}
