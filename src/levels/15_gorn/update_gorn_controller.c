#include "common.h"
#include "structs/ui.h"
#include "enums/hero_state.h"
#include "structs/ship_item.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/save.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/math.h"
#include "game/camera.h"
#include "pvars/gorn_controller.h"
#include "globals/game_flag_table.h"
#include "globals/gorn_challenge_vars.h"

/* A moby: one 0x100-byte entry of the moby table. */


extern GornChallengeVars g_level_challenge_state_l15;
extern ShipItem g_ship_items_l15[];
extern GameFlagTable g_game_flag_table;
extern Moby *g_moby_pool_start_l15;
extern s32 g_gorn_timer_start_value;
extern s32 g_gorn_timer_limit_value;
extern void (*g_challenge_callback_a)(void);
extern void (*g_challenge_callback_b)(void);
extern s32 g_challenge_completed_b;
extern s32 g_challenge_completed_c;
extern s32 g_challenge_completed_d;
extern s32 g_current_game_mode_l15;
extern f32 g_hud_scale_l15;
extern s32 g_item_state_words[];
extern s32 g_selected_mission_kind_l15 __attribute__((sda));
extern Moby *g_hud_blink_moby_l15 __attribute__((sda));
extern s32 g_feltzin_needs_reset_l15 __attribute__((sda));
extern s32 g_gorn_weapon_slot_index __attribute__((sda));
extern s32 g_mission_initialized_l15 __attribute__((sda));
extern s32 g_gorn_path_effect __attribute__((sda));
extern s32 g_label_sprite_a __attribute__((sda));
extern s32 g_label_sprite_b __attribute__((sda));
extern s32 g_label_sprite_c __attribute__((sda));
extern s32 g_feltzin_intro_done_l15 __attribute__((sda));
extern s32 g_feltzin_menu_opened_l15 __attribute__((sda));
extern s32 g_gorn_message_counter __attribute__((sda));
extern s32 g_gorn_save_loaded_flag __attribute__((sda));
extern s32 g_feltzin_challenge_data_l15 __attribute__((sda));
extern s32 g_gorn_cutscene_active_flag __attribute__((sda));
extern s32 g_gorn_hud_first_flag __attribute__((sda));
extern s32 g_gorn_setup_flag __attribute__((sda));
extern s32 g_level_frame_count_l15 __attribute__((sda));
extern UiState *g_ui_l15 MACRO_ADDR;
extern s32 g_reward_active_flag_l15 __attribute__((sda));

extern s32 status_any_record_nonzero(void);
extern void gorn_cutscene_update(Moby *moby);
extern void ApplyGornStageMaterials(Moby *moby);
extern void scene_trigger_update(Moby *moby);
extern void gorn_path_marker_course_update(Moby *moby);
extern s32 DrawGornStageHud(void);
extern void mission_reset_counters(void);
extern void mission_reset_counters_alt(void);
extern s32 moby_l15_apply_hit_damage(Moby *moby, s32 keep);

/* Update of the Gorn mission controller; the same body as Hrugis's UpdateHrugisController.
   State 0 sets up the mission state, its callbacks and the controller's timers, finds
   the first record of g_ship_items_l15 with both fields set and loads the saved
   completion counts. State 1 runs the shared update and the chosen kind's handler.
   State 3 waits for cam_is_mode_active, then counts the round and goes back to state 1. */
void UpdateGornController(Moby *moby)
{
    GornControllerVars *vars = moby->pvars;
    u8 completed0;
    u8 completed1;
    u8 completed2;
    u8 completed3;

    switch (moby->state) {
    case 0:
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->state = 1;
        g_level_challenge_state_l15.initial = vars->index;
        g_level_challenge_state_l15.scale = 8.0f;
        g_selected_mission_kind_l15 = -2;
        g_level_challenge_state_l15.unk_024 = 1;
        g_hud_blink_moby_l15 = moby;
        g_feltzin_needs_reset_l15 = 1;
        g_gorn_weapon_slot_index = 0;
        g_mission_initialized_l15 = 0;
        g_gorn_path_effect = 0;
        g_label_sprite_a = 0;
        g_label_sprite_b = 0;
        g_label_sprite_c = 0;
        g_feltzin_intro_done_l15 = 0;
        g_feltzin_menu_opened_l15 = 0;
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->state = 1;
        vars->unk_34 = 0;
        g_gorn_message_counter = 0;
        vars->timer_50 = 5400;
        vars->unk_54 = 120;
        vars->timer_64 = 240;
        vars->timer_6C = 180;
        vars->unk_68 = 360;
        g_gorn_timer_start_value = 540;
        g_gorn_timer_limit_value = 360;
        g_level_challenge_state_l15.reset = mission_reset_counters;
        g_level_challenge_state_l15.reset_all = mission_reset_counters_alt;
        g_gorn_save_loaded_flag = 0;
        g_level_challenge_state_l15.on_hit = moby_l15_apply_hit_damage;
        g_level_challenge_state_l15.controller = moby;
        hero_set_state_value_a(1);
        hero_set_state_value_b(0);
        while (!g_ship_items_l15[slot_find_active_in_chain(g_gorn_weapon_slot_index)].is_active
               || !g_ship_items_l15[slot_find_active_in_chain(g_gorn_weapon_slot_index)].is_selectable)
            ++g_gorn_weapon_slot_index;
        completed0 = g_game_flag_table.completions_06B[0];
        completed1 = g_game_flag_table.completions_06B[1];
        completed2 = g_game_flag_table.completions_06B[2];
        completed3 = g_game_flag_table.completions_06B[3];
        g_challenge_callback_a = mission_reset_counters;
        g_challenge_callback_b = mission_reset_counters_alt;
        g_challenge_completed_b = completed1;
        g_challenge_completed_c = completed2;
        g_challenge_completed_d = completed3;
        g_feltzin_challenge_data_l15 = completed0;
        if (!g_feltzin_challenge_data_l15)
            g_gorn_cutscene_active_flag = 1;
        else
            g_gorn_cutscene_active_flag = 0;
        if (g_hero.moby != 0)
            g_hero.moby->flags |= 0x41;
        /* fall through */
    case 1: {
        /* One 1 for the stores and the test below: literal 1s compile differently. */
        s32 on = 1;

        level_select_random_object();
        level_store_pair_with_increment((s32)(g_hud_scale_l15 * -230.0f + 0.5f), 2);
        if (!g_gorn_hud_first_flag) {
            moby_set_flag_bit(&g_moby_pool_start_l15[vars->moby], 1);
            g_gorn_hud_first_flag = on;
            g_gorn_message_counter = 0;
        }
        if (g_gorn_message_counter++ < 5 || g_current_game_mode_l15 == 2)
            break;

        hero_l00_set_move_state(HERO_STATE_RIDE, 0);
        if (g_feltzin_needs_reset_l15) {
            hero_set_state_value_c(on);
            g_selected_mission_kind_l15 = LockedEntryMenuInput();
            if (g_selected_mission_kind_l15 != -2)
                ship_save_transform_state();
            break;
        }
        if (!g_gorn_setup_flag) {
            subtitle_request_voice_line(0xA17, 0x6E);
            g_gorn_setup_flag = on;
        }
        if ((g_item_state_words[5] == on || g_item_state_words[5] == 5 || g_item_state_words[5] == 10)
            && !status_any_record_nonzero() && !g_gorn_save_loaded_flag) {
            subtitle_request_voice_line(0xA18, 0x6F);
            g_gorn_save_loaded_flag = 1;
        }
        if (fast_dec_word_timer(&vars->unk_68))
            g_level_challenge_state_l15.timer = 0;
        else
            g_level_challenge_state_l15.timer = 1;
        hero_set_state_value_c(0);
        if (g_selected_mission_kind_l15 != -2 && g_level_frame_count_l15 >= 3) {
            switch (g_selected_mission_kind_l15) {
            case 0:
                gorn_cutscene_update(moby);
                break;
            case 1:
                ApplyGornStageMaterials(moby);
                break;
            case 2:
                scene_trigger_update(moby);
                break;
            case 3:
                gorn_path_marker_course_update(moby);
                break;
            }
        }
        if (g_ui_l15 && !g_feltzin_intro_done_l15 && !g_reward_active_flag_l15) {
            level_store_value_pair(0, DrawGornStageHud);
            g_feltzin_menu_opened_l15 = 0;
            g_feltzin_intro_done_l15 = 1;
        }
        break;
    }
    case 2:
        break;
    case 3:
        if (!cam_is_mode_active()) {
            g_level_challenge_state_l15.timer = 0;
            g_level_challenge_state_l15.rounds++;
            moby->state = 1;
        }
        break;
    }
}
