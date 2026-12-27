#include "names.h"
/* UpdateHrugisController_us2, the v2.00 copy of UpdateHrugisController: the same C, except that state 0
   no longer searches for a record to start from. It sets g_mission_record_index to 1 directly, and
   sets g_feltzin_needs_reset_l10 after the zeroed counters instead of before them. */
#include "common.h"
#include "enums/progress_flag.h"
#include "structs/ui_us2.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "enums/hero_state.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/text.h"
#include "structs/space_mission.h"
#include "pvars/hrugis_finish_mission_reward.h"
#include "structs/ship_item.h"

/* A moby: one 0x100-byte entry of the moby table. */

/* The controller's instance data. */

extern SpaceMissionState g_space_mission_state_l10;
extern u8 g_game_flag_table[];
extern Moby *g_moby_pool_start_l10;            /* the moby table */
extern s32 g_mission_timer_a;
extern s32 g_mission_timer_b;
extern void (*g_mission_reset_callback)(void);
extern void (*g_mission_reset_alt_callback)(void);
/* The completion counts while the level runs: kind 0 at g_feltzin_challenge_data_l10 (sda), 1 to 3
   here (absolute). */
extern s32 g_mission_completed_first;
extern s32 g_mission_completed_second;
extern s32 g_mission_completed_third;
extern s32 g_current_game_mode_l10;
extern f32 g_hud_scale_l10;
extern s32 g_item_state_words[];
extern s32 g_selected_mission_kind __attribute__((sda));  /* the selected kind, -2 for none */
extern Moby *g_hud_blink_moby __attribute__((sda));
extern s32 g_feltzin_needs_reset_l10 __attribute__((sda));  /* set while a kind is being chosen */
extern s32 g_mission_record_index __attribute__((sda));  /* index of a g_ship_items_l10 record */
extern s32 g_mission_initialized __attribute__((sda));
extern s32 g_gate_pending_moby __attribute__((sda));
extern s32 g_hud_label_sprite_first __attribute__((sda));
extern s32 g_hud_label_sprite_second __attribute__((sda));
extern s32 g_hud_label_sprite_third __attribute__((sda));
extern s32 g_feltzin_intro_done_l10 __attribute__((sda));
extern s32 g_feltzin_menu_opened_l10 __attribute__((sda));
extern s32 g_state_frame_count __attribute__((sda));  /* frames in state 1 */
extern s32 g_subtitle_second_queued __attribute__((sda));  /* subtitle 0xA18 queued */
extern s32 g_feltzin_challenge_data_l10 __attribute__((sda));
extern s32 g_no_first_completion_flag __attribute__((sda));  /* no kind 0 completion yet */
extern s32 g_moby_enabled_flag __attribute__((sda));  /* vars->moby enabled */
extern s32 g_subtitle_first_queued __attribute__((sda));  /* subtitle 0xA17 queued */
extern s32 g_level_frame_count_l10 __attribute__((sda));
extern UiState *g_ui_l10 MACRO_ADDR;
extern s32 g_reward_active_flag __attribute__((sda));

extern s32 hero_set_move_state_l00_us2(s32 action, s32 animate);
extern s32 LockedEntryMenuInput_us2(void);
extern s32 subtitle_request_voice_line_us2(s32 key, s32 selection);
extern void mission_first_update_us2(Moby *moby);
extern void mission_second_update_us2(Moby *moby);
extern void mission_third_update_us2(Moby *moby);
extern void UpdateGateCourse_us2(Moby *moby);
extern void level_store_value_pair_us2(s32 a0, void (*callback)(void));
extern s32 DrawHrugisMissionHud_us2(void);
extern void mission_reset_counters_us2(void);
extern void mission_reset_counters_alt_us2(void);
extern s32 ProcessObjectCollisionDamage(Moby *moby, s32 keep);

/* Update of the Hrugis mission controller. State 0 sets up the mission state, its
   callbacks and the controller's timers and loads the saved completion counts. State 1 runs the shared update:
   after five frames it lets a kind be chosen, queues two subtitles and runs the chosen
   kind's handler. State 3 waits for ship_is_after_scene, then counts the round and goes
   back to state 1. */
void UpdateHrugisController_us2(Moby *moby)
{
    HrugisFinishMissionRewardVars *vars = moby->pvars;
    u8 completed0;
    u8 completed1;
    u8 completed2;
    u8 completed3;

    switch (moby->state) {
    case 0:
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->state = 1;
        g_space_mission_state_l10.arena_sphere = vars->index;
        g_space_mission_state_l10.ship_speed = 8.0f;
        g_selected_mission_kind = -2;
        g_space_mission_state_l10.enabled = 1;
        g_hud_blink_moby = moby;
        g_feltzin_needs_reset_l10 = 1;
        g_mission_record_index = 1;
        g_mission_initialized = 0;
        g_gate_pending_moby = 0;
        g_hud_label_sprite_first = 0;
        g_hud_label_sprite_second = 0;
        g_hud_label_sprite_third = 0;
        g_feltzin_intro_done_l10 = 0;
        g_feltzin_menu_opened_l10 = 0;
        g_feltzin_needs_reset_l10 = 1;
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->state = 1;
        vars->unk_34 = 0;
        g_state_frame_count = 0;
        vars->timer_40 = 162000;
        vars->timer = 240;
        vars->unk_44 = 120;
        vars->unk_54 = 480;
        vars->timer_58 = 120;
        vars->unk_48 = 10800;
        vars->unk_5C = 150;
        g_mission_timer_a = 540;
        g_mission_timer_b = 360;
        g_subtitle_second_queued = 0;
        g_space_mission_state_l10.reset = mission_reset_counters_us2;
        g_space_mission_state_l10.reset_all = mission_reset_counters_alt_us2;
        g_space_mission_state_l10.on_hit = ProcessObjectCollisionDamage;
        g_space_mission_state_l10.controller = moby;
        space_set_no_enemies(1);
        space_set_is_race(0);
        completed0 = g_game_flag_table[PROGRESS_HRUGIS_CHALLENGES];
        completed1 = g_game_flag_table[PROGRESS_HRUGIS_CHALLENGES + 1];
        completed2 = g_game_flag_table[PROGRESS_HRUGIS_CHALLENGES + 2];
        completed3 = g_game_flag_table[PROGRESS_HRUGIS_CHALLENGES + 3];
        g_mission_reset_callback = mission_reset_counters_us2;
        g_mission_reset_alt_callback = mission_reset_counters_alt_us2;
        g_mission_completed_first = completed1;
        g_mission_completed_second = completed2;
        g_mission_completed_third = completed3;
        g_feltzin_challenge_data_l10 = completed0;
        if (!g_feltzin_challenge_data_l10)
            g_no_first_completion_flag = 1;
        else
            g_no_first_completion_flag = 0;
        if (g_hero.moby != 0)
            g_hero.moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        /* fall through */
    case 1: {
        /* One 1 for the stores and the test below: literal 1s compile differently. */
        s32 on = 1;

        space_pick_attacking_kind();
        subtitle_set_offset((s32)(g_hud_scale_l10 * -230.0f + 0.5f), 2);
        if (g_space_mission_state_l10.mission != g_selected_mission_kind) {
            g_space_mission_state_l10.mission = g_selected_mission_kind;
            g_space_mission_state_l10.crashes = 0;
        }
        if (!g_moby_enabled_flag) {
            moby_switch(&g_moby_pool_start_l10[vars->moby], 1);
            g_moby_enabled_flag = on;
            g_state_frame_count = 0;
        }
        if (g_state_frame_count++ < 5 || g_current_game_mode_l10 == 2)
            break;

        hero_set_move_state_l00_us2(HERO_STATE_RIDE, 0);
        if (g_feltzin_needs_reset_l10) {
            space_set_ship_stopped(on);
            g_selected_mission_kind = LockedEntryMenuInput_us2();
            if (g_selected_mission_kind != -2)
                ship_save_transform_state();
            break;
        }
        if (!g_subtitle_first_queued) {
            subtitle_request_voice_line_us2(0xA17, 0x6E);
            g_subtitle_first_queued = on;
        }
        if ((g_item_state_words[0] == on || g_item_state_words[0] == 5 || g_item_state_words[0] == 10)
            && !status_any_record_nonzero() && !g_subtitle_second_queued) {
            subtitle_request_voice_line_us2(0xA18, 0x6F);
            g_subtitle_second_queued = 1;
        }
        if (fast_dec_word_timer(&vars->unk_54))
            g_space_mission_state_l10.cease_fire = 0;
        else
            g_space_mission_state_l10.cease_fire = 1;
        space_set_ship_stopped(0);
        if (g_selected_mission_kind != -2 && g_level_frame_count_l10 >= 3) {
            switch (g_selected_mission_kind) {
            case 0:
                mission_first_update_us2(moby);
                break;
            case 1:
                mission_second_update_us2(moby);
                break;
            case 2:
                mission_third_update_us2(moby);
                break;
            case 3:
                UpdateGateCourse_us2(moby);
                break;
            }
        }
        if (g_ui_l10 && !g_feltzin_intro_done_l10 && !g_reward_active_flag) {
            level_store_value_pair_us2(0, DrawHrugisMissionHud_us2);
            g_feltzin_menu_opened_l10 = 0;
            g_feltzin_intro_done_l10 = 1;
        }
        break;
    }
    case 2:
        break;
    case 3:
        if (!ship_is_after_scene()) {
            g_space_mission_state_l10.cease_fire = 0;
            g_space_mission_state_l10.wave++;
            moby->state = 1;
        }
        break;
    }
}
