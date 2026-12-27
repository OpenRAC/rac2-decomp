#include "common.h"
#include "structs/ui_pal.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/camera.h"
#include "pvars/feltzin_challenge.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "globals/feltzin_challenge_state.h"

extern FeltzinChallengeState g_level_challenge_state_l05;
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
extern int hero_l00_set_move_state_pal(int, int);
extern int LockedEntryMenuInput_pal(void);
extern void ship_save_transform_state_pal(void);
extern int subtitle_request_voice_line_pal(int, int);
extern void feltzin_mission_one_update_pal(void *), feltzin_mission_two_update_pal(void *);
extern void feltzin_mission_three_update_pal(void *), UpdateFeltzinGateCourse_pal(void *);
extern void level_store_value_pair_pal(int, void *);
extern void feltzin_challenge_reset_free_records_pal(void), feltzin_challenge_shutdown_pal(void);
extern s32 draw_feltzin_combat_hud_pal(void);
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
/* feltzin_challenge_controller_update_pal, the PAL copy of feltzin_challenge_controller_update: the same C, where the frame counts are
   scaled to 50 Hz and the search for the first usable g_ship_items_l05 entry becomes g_feltzin_active_slot_index = 1.
   The first frame resets the control record, the timers in the moby's state and the saved mode record,
   and sets flags on the hero's moby; later frames run level_select_random_object and, after five settled
   frames, put the hero in action 0x31 and dispatch on the mode in g_feltzin_menu_mode. */
void feltzin_challenge_controller_update_pal(Moby *object)
{
    FeltzinChallengeVars *state = object->pvars;
    int one;
    Moby *hero_moby;
    switch ((unsigned char)(s8)object->state) {
    case 0:
        object->draw_dist = 0x1FF;
        object->update_dist = 0xFF;
        object->state = 1;
        g_level_challenge_state_l05.count = state->unk_00;
        g_level_challenge_state_l05.radius = 8.0f;
        g_feltzin_menu_mode = -2;
        g_level_challenge_state_l05.enabled = 1;
        g_feltzin_controller_moby = (int)object;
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
        object->draw_dist = 0x1FF;
        object->update_dist = 0xFF;
        object->state = 1;
        state->stage = 0;
        g_feltzin_frame_counter = 0;
        state->warmup = 4500; state->delay = 6000;
        state->first = 125; state->second = 150;
        state->third = 250; state->fourth = 400;
        state->fifth = 100; state->timeout = 90000;
        g_feltzin_countdown[0] = 450;
        g_level_challenge_state_l05.callbacks[0] = feltzin_challenge_reset_free_records_pal;
        g_level_challenge_state_l05.callbacks[1] = feltzin_challenge_shutdown_pal;
        g_level_challenge_state_l05.callbacks[2] = feltzin_target_damage;
        g_level_challenge_state_l05.object = object;
        hero_set_state_value_a(1);
        hero_set_state_value_b(0);
        g_feltzin_reset_callback[0] = (int)feltzin_challenge_reset_free_records_pal;
        g_feltzin_shutdown_callback[0] = (int)feltzin_challenge_shutdown_pal;
        g_feltzin_challenge_data = g_game_flag_table[0x61];
        g_feltzin_challenge_param_a[0] = g_game_flag_table[0x62];
        g_feltzin_challenge_param_b[0] = g_game_flag_table[0x63];
        g_feltzin_challenge_param_c[0] = g_game_flag_table[0x64];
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
        g_level_challenge_state_l05.mode = 4;
        g_level_challenge_state_l05.settings[0] = state->unk_04;
        g_level_challenge_state_l05.settings[1] = state->unk_08;
        g_level_challenge_state_l05.settings[2] = state->unk_0C;
        g_level_challenge_state_l05.settings[3] = state->unk_10;
        hero_moby = g_hero.moby;
        if (hero_moby)
            hero_moby->flags |= 0x41;
        /* fall through */
    case 1:
        one = 1;
        level_select_random_object();
        level_store_pair_with_increment((int)(g_hud_scale_l05[0] * -230.0f + 0.5f), 2);
        if (!g_feltzin_init_flag_a) {
            moby_set_flag_bit(&g_moby_pool_start_l05[0][state->target],1);
            g_feltzin_init_flag_a = one;
            g_feltzin_frame_counter = 0;
        }
        if (g_feltzin_frame_counter++ < 5 || g_current_game_mode_l05[0] == GAME_MODE_CUTSCENE) break;
        hero_l00_set_move_state_pal(HERO_STATE_RIDE,0);
        if (g_feltzin_needs_reset) {
            hero_set_state_value_c(1);
            g_feltzin_menu_mode = LockedEntryMenuInput_pal();
            if (g_feltzin_menu_mode != -2) ship_save_transform_state_pal();
            break;
        }
        if (!g_feltzin_init_flag_b) {
            subtitle_request_voice_line_pal(0xA17,110);
            g_feltzin_init_flag_b = one;
        }
        if (fast_dec_word_timer(&state->fourth)) g_level_challenge_state_l05.pending = 0;
        else g_level_challenge_state_l05.pending = one;
        hero_set_state_value_c(0);
        if (g_feltzin_menu_mode != -2 && g_level_frame_count_l05 >= 3) {
            switch (g_feltzin_menu_mode) {
            case 0: feltzin_mission_one_update_pal(object); break;
            case 1: feltzin_mission_two_update_pal(object); break;
            case 2: feltzin_mission_three_update_pal(object); break;
            case 3: UpdateFeltzinGateCourse_pal(object); break;
            }
        }
        if (g_ui_l05 && !g_feltzin_intro_done && !g_feltzin_menu_started) {
            level_store_value_pair_pal(0,draw_feltzin_combat_hud_pal);
            g_feltzin_menu_opened = 0;
            g_feltzin_intro_done = 1;
        }
        break;
    case 2: break;
    case 3:
        if (!cam_is_mode_active()) {
            g_level_challenge_state_l05.pending = 0;
            g_level_challenge_state_l05.wave++;
            object->state = 1;
        }
        break;
    }
}
