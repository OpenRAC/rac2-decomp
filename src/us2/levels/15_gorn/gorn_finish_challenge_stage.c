#include "common.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "pvars/gorn_controller.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/hero.h"

extern Moby *g_moby_pool_start_l15;

typedef struct { char pad[0x270]; int id; } GornData;
extern int g_current_game_mode_l15 MACRO_ADDR;
extern UiState *g_ui_l15 __attribute__((sda));
extern int g_reward_active_flag_l15 __attribute__((sda));
extern int g_feltzin_challenge_data_l15[4] __attribute__((sda));
extern int g_gorn_reward_table[4][3] __attribute__((sda));
extern int g_feltzin_menu_opened_l15 __attribute__((sda)), g_feltzin_intro_done_l15 __attribute__((sda));
extern int g_feltzin_selected_entry_l15 __attribute__((sda)), g_gorn_cutscene_started_flag __attribute__((sda));
extern int g_gorn_finished_stage_num, g_player_bolts;
extern unsigned char g_extras_unlocked_flag;
/* Absolute suffix view shared with snd_clamp_copy_volumes. */
extern int D_L15_001B1520_4[] MACRO_ADDR;
extern void level_store_value_pair_us2(int, void *);
extern s32 gorn_reward_panel_draw_us2(void);
extern void snd_clamp_copy_volumes(void);
extern void ResetGornStageCounters(void *);
/* Ends a Gorn challenge stage: stops its sound, pays the reward, shows the reward panel and then picks the next menu entry. */
void gorn_finish_challenge_stage_us2(Moby *moby, int stage_num)
{
    GornControllerVars *vars = moby->pvars;
    Moby *target_moby = &g_moby_pool_start_l15[vars->linked_moby];
    GornData *data = target_moby->pvars;
    int sound_id = data->id;
    if (sound_id != -1) {
        VoicePoolRow *entry = VOICE_ROW(sound_id);
        if ((char *)entry->voice.moby == target_moby && entry->voice.state)
            snd_stop_voice(sound_id);
    }
    data->id = -1;
    if (g_current_game_mode_l15 == 2) {
        return;
    }
    if (!fast_dec_word_timer(&vars->timer_6C)) {
        return;
    }
    if (g_ui_l15 && !g_reward_active_flag_l15) {
        int times_done, reward;
        FadeToBlack(30);
        level_store_value_pair_us2(0, gorn_reward_panel_draw_us2);
        times_done = g_feltzin_challenge_data_l15[stage_num];
        reward = g_gorn_reward_table[stage_num][times_done < 3 ? times_done : 2];
        g_reward_active_flag_l15 = 1;
        g_gorn_finished_stage_num = stage_num;
        g_feltzin_menu_opened_l15 = 0;
        g_feltzin_intro_done_l15 = 0;
        if (g_extras_unlocked_flag) reward *= 10;
        g_feltzin_challenge_data_l15[stage_num] = times_done + 1;
        g_player_bolts = g_player_bolts + reward;
        snd_clamp_copy_volumes();
        MemcardSave(0, -1);
    }
    hero_set_state_value_c(1);
    if (!fast_dec_word_timer(&vars->timer_50)) {
        if (g_pad_state.pressed & PAD_CROSS) {
            g_reward_active_flag_l15 = 0;
            vars->timer_50 = 5400;
            FadeToBlack(30);
            hero_set_state_value_c(0);
            vars->timer_6C = 120;
            if (g_feltzin_challenge_data_l15[0]) {
                if (D_L15_001B1520_4[1] && D_L15_001B1520_4[2]) {
                    g_feltzin_selected_entry_l15 = 3;
                } else if (g_feltzin_challenge_data_l15[0]) {
                    if (D_L15_001B1520_4[1]) {
                        g_feltzin_selected_entry_l15 = 2;
                    } else {
                        g_feltzin_selected_entry_l15 = 1;
                    }
                }
            }
            g_gorn_cutscene_started_flag = 0;
            ResetGornStageCounters(moby);
        } else if (g_pad_state.pressed & PAD_TRIANGLE) {
            game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 4, 0, 0);
        }
    } else {
        vars->timer_50 = 5400;
    }
}
