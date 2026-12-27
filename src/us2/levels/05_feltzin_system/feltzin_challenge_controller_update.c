#include "names.h"
#include "enums/progress_flag.h"
/* feltzin_challenge_controller_update_us2, the USA v2.00 copy of feltzin_challenge_controller_update: the same C, without the loop that
   skipped unusable g_ship_items_l05 entries. g_feltzin_active_slot_index now starts at 1, and g_feltzin_needs_reset is set
   after the other flags. */
#include "common.h"
#include "structs/ui_us2.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/camera.h"
#include "pvars/feltzin_challenge.h"
#include "game/moby.h"
#include "game/text.h"
#include "structs/space_mission.h"

extern SpaceMissionState g_space_mission_state_l05;
extern unsigned char g_game_flag_table[];
extern unsigned char g_fog_color_red_l05[] __attribute__((sda)), g_fog_color_green_l05[] __attribute__((sda)), g_fog_color_blue_l05[] __attribute__((sda));
extern float g_fog_near_l05[] __attribute__((sda)), g_fog_far_l05[] __attribute__((sda)), g_fog_near_intensity_l05[] __attribute__((sda)), g_fog_far_intensity_l05[] __attribute__((sda));
extern int g_ship_settings_word[] __attribute__((sda));
extern unsigned char g_feltzin_record_flag_a[] __attribute__((sda)), g_feltzin_record_flag_b[] __attribute__((sda)), g_feltzin_record_flag_c[] __attribute__((sda));
extern float g_feltzin_record_float_a[] __attribute__((sda)), g_feltzin_record_float_b[] __attribute__((sda)), g_feltzin_record_float_c[] __attribute__((sda)), g_feltzin_record_float_d[] __attribute__((sda));
extern int g_feltzin_record_word[] __attribute__((sda)), g_feltzin_countdown[] __attribute__((sda));
extern int g_feltzin_reset_callback[] __attribute__((sda)), g_feltzin_shutdown_callback[] __attribute__((sda));
extern int g_feltzin_challenge_param_a[] __attribute__((sda)), g_feltzin_challenge_param_b[] __attribute__((sda)), g_feltzin_challenge_param_c[] __attribute__((sda));
extern int g_current_game_mode_l05[] __attribute__((sda));
extern UiState *g_ui_l05 MACRO_ADDR;
extern float g_hud_scale_l05[] __attribute__((sda));
extern Moby *g_moby_pool_start_l05[] __attribute__((sda));
extern int hero_set_move_state_l00_us2(int, int);
extern int LockedEntryMenuInput_us2(void);
extern int subtitle_request_voice_line_us2(int, int);
extern void feltzin_mission_one_update_us2(void *), feltzin_mission_two_update_us2(void *);
extern void feltzin_mission_three_update_us2(void *), UpdateFeltzinGateCourse_us2(void *);
extern void level_store_value_pair_us2(int, void *);
extern void feltzin_challenge_reset_free_records(void), feltzin_challenge_shutdown_us2(void);
extern s32 DrawFeltzinCombatHud_us2(void);
extern int feltzin_target_damage(char *, int);
extern int g_feltzin_menu_mode __attribute__((sda));
extern int g_feltzin_controller_moby __attribute__((sda));
extern int g_feltzin_needs_reset __attribute__((sda));
extern int g_feltzin_active_slot_index __attribute__((sda));
extern int g_feltzin_challenge_active __attribute__((sda));
extern int g_feltzin_record_a __attribute__((sda));
extern int g_feltzin_record_b __attribute__((sda));
extern int g_feltzin_record_c __attribute__((sda));
extern int g_feltzin_hud_sprite_a __attribute__((sda));
extern int g_feltzin_hud_sprite_b __attribute__((sda));
extern int g_feltzin_hud_sprite_c __attribute__((sda));
extern int g_feltzin_intro_done __attribute__((sda));
extern int g_feltzin_menu_opened __attribute__((sda));
extern int g_feltzin_frame_counter __attribute__((sda));
extern int g_feltzin_challenge_data __attribute__((sda));
extern int g_feltzin_no_challenge_flag __attribute__((sda));
extern int g_feltzin_init_flag_a __attribute__((sda));
extern int g_feltzin_init_flag_b __attribute__((sda));
extern int g_level_frame_count_l05 __attribute__((sda));
extern int g_feltzin_menu_started __attribute__((sda));
/* Per-frame update. The first frame resets the control record, the timers in the moby's state and
   the saved mode record and sets flags on the hero's moby; later frames run space_pick_attacking_kind and,
   after five settled frames, put the hero in action 0x31 and dispatch on the mode in
   g_feltzin_menu_mode. */
void feltzin_challenge_controller_update_us2(Moby *moby)
{
    FeltzinChallengeVars *sub = moby->pvars;
    int one;
    Moby *p;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->state = 1;
        g_space_mission_state_l05.arena_sphere = sub->unk_00;
        g_space_mission_state_l05.ship_speed = 8.0f;
        g_feltzin_menu_mode = -2;
        g_space_mission_state_l05.enabled = 1;
        g_feltzin_controller_moby = (int)moby;
        g_feltzin_active_slot_index = 1;
        g_feltzin_challenge_active = 0;
        g_feltzin_record_a = 0;
        g_feltzin_record_b = 0;
        g_feltzin_record_c = 0;
        g_feltzin_hud_sprite_a = 0;
        g_feltzin_hud_sprite_b = 0;
        g_feltzin_hud_sprite_c = 0;
        g_feltzin_intro_done = 0;
        g_feltzin_menu_opened = 0;
        g_feltzin_needs_reset = 1;
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->state = 1;
        sub->stage = 0;
        g_feltzin_frame_counter = 0;
        sub->warmup = 5400; sub->delay = 7200;
        sub->first = 150; sub->second = 180;
        sub->third = 300; sub->fourth = 480;
        sub->fifth = 120; sub->timeout = 108000;
        g_feltzin_countdown[0] = 540;
        g_space_mission_state_l05.reset = feltzin_challenge_reset_free_records;
        g_space_mission_state_l05.reset_all = feltzin_challenge_shutdown_us2;
        g_space_mission_state_l05.on_hit = feltzin_target_damage;
        g_space_mission_state_l05.controller = moby;
        space_set_no_enemies(1);
        space_set_is_race(0);
        g_feltzin_reset_callback[0] = (int)feltzin_challenge_reset_free_records;
        g_feltzin_shutdown_callback[0] = (int)feltzin_challenge_shutdown_us2;
        g_feltzin_challenge_data = g_game_flag_table[PROGRESS_FELTZIN_CHALLENGES];
        g_feltzin_challenge_param_a[0] = g_game_flag_table[PROGRESS_FELTZIN_CHALLENGES + 1];
        g_feltzin_challenge_param_b[0] = g_game_flag_table[PROGRESS_FELTZIN_CHALLENGES + 2];
        g_feltzin_challenge_param_c[0] = g_game_flag_table[PROGRESS_FELTZIN_CHALLENGES + 3];
        if (!g_feltzin_challenge_data) g_feltzin_no_challenge_flag = 1;
        else g_feltzin_no_challenge_flag = 0;
        g_feltzin_record_flag_a[0] = g_fog_color_red_l05[0];
        g_feltzin_record_flag_b[0] = g_fog_color_green_l05[0];
        g_feltzin_record_flag_c[0] = g_fog_color_blue_l05[0];
        g_feltzin_record_float_b[0] = g_fog_far_l05[0];
        g_feltzin_record_float_d[0] = g_fog_far_intensity_l05[0];
        g_feltzin_record_float_a[0] = g_fog_near_l05[0];
        g_feltzin_record_float_c[0] = g_fog_near_intensity_l05[0];
        g_feltzin_record_word[0] = g_ship_settings_word[0];
        g_space_mission_state_l05.hazard_count = 4;
        g_space_mission_state_l05.hazard_spheres[0] = sub->unk_04;
        g_space_mission_state_l05.hazard_spheres[1] = sub->unk_08;
        g_space_mission_state_l05.hazard_spheres[2] = sub->unk_0C;
        g_space_mission_state_l05.hazard_spheres[3] = sub->unk_10;
        p = g_hero.moby;
        if (p)
            p->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        /* fall through */
    case 1:
        one = 1;
        space_pick_attacking_kind();
        subtitle_set_offset((int)(g_hud_scale_l05[0] * -230.0f + 0.5f), 2);
        if (!g_feltzin_init_flag_a) {
            moby_switch(&g_moby_pool_start_l05[0][sub->target],1);
            g_feltzin_init_flag_a = one;
            g_feltzin_frame_counter = 0;
        }
        if (g_feltzin_frame_counter++ < 5 || g_current_game_mode_l05[0] == GAME_MODE_CUTSCENE) break;
        hero_set_move_state_l00_us2(HERO_STATE_RIDE,0);
        if (g_feltzin_needs_reset) {
            space_set_ship_stopped(1);
            g_feltzin_menu_mode = LockedEntryMenuInput_us2();
            if (g_feltzin_menu_mode != -2) ship_save_transform_state();
            break;
        }
        if (!g_feltzin_init_flag_b) {
            subtitle_request_voice_line_us2(0xA17,110);
            g_feltzin_init_flag_b = one;
        }
        if (fast_dec_word_timer(&sub->fourth)) g_space_mission_state_l05.cease_fire = 0;
        else g_space_mission_state_l05.cease_fire = one;
        space_set_ship_stopped(0);
        if (g_feltzin_menu_mode != -2 && g_level_frame_count_l05 >= 3) {
            switch (g_feltzin_menu_mode) {
            case 0: feltzin_mission_one_update_us2(moby); break;
            case 1: feltzin_mission_two_update_us2(moby); break;
            case 2: feltzin_mission_three_update_us2(moby); break;
            case 3: UpdateFeltzinGateCourse_us2(moby); break;
            }
        }
        if (g_ui_l05 && !g_feltzin_intro_done && !g_feltzin_menu_started) {
            level_store_value_pair_us2(0,DrawFeltzinCombatHud_us2);
            g_feltzin_menu_opened = 0;
            g_feltzin_intro_done = 1;
        }
        break;
    case 2: break;
    case 3:
        if (!ship_is_after_scene()) {
            g_space_mission_state_l05.cease_fire = 0;
            g_space_mission_state_l05.wave++;
            moby->state = 1;
        }
        break;
    }
}
