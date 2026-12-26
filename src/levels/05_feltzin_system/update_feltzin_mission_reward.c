#include "common.h"
#include "enums/game_mode.h"
#include "pvars/feltzin_challenge.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/hero.h"

extern u8 *g_feltzin_target_mobys;
extern int g_game_l05_mode;
extern int g_feltzin_mission_data __attribute__((sda));
extern int g_feltzin_menu_started __attribute__((sda));
extern int g_feltzin_challenge_data[] MACRO_ADDR;
extern int g_feltzin_challenge_data_gp[] SDATA(D_L05_001B1350);
extern int g_feltzin_reward_table[][3];
extern int g_feltzin_reward_table_gp[][3] SDATA(D_L05_001B13F8);
extern int g_feltzin_menu_opened __attribute__((sda));
extern int g_feltzin_intro_done __attribute__((sda));
extern int g_feltzin_selected_entry __attribute__((sda));
extern int g_feltzin_mission;
extern u8 g_extras_unlocked_flag;
extern int g_player_bolts;
extern int g_player_bolts_gp SDATA(D_001A79F8);
extern unsigned int g_pad_held_flags;
extern int hud_draw_feltzin_mission_reward(void);
extern void feltzin_mission_clamp_save_counts(void);
/* Independent sibling retail callers pass the same actor to this reset. */
extern void feltzin_challenge_reset(void *);

typedef struct { u8 pad[0x270]; int id; } MissionState;

/* Once per mission slot: pays the bolt reward for this completion (the table's column is capped
   at the third, times ten when g_extras_unlocked_flag is set), then waits for the prompt's buttons. */
void UpdateFeltzinMissionReward(Moby *actor, int mission)
{
    FeltzinChallengeVars *state = actor->pvars;
    Moby *owner = g_feltzin_target_mobys + (state->owner << 8);
    MissionState *ownerState = owner->pvars;
    int sound = ownerState->id;
    if (sound != -1) {
        VoicePoolRow *record = VOICE_ROW(sound);
        if ((u8 *)record->voice.moby == owner && record->voice.state != VOICE_FREE)
            snd_stop_voice(sound);
    }
    ownerState->id = -1;
    if (g_game_l05_mode == GAME_MODE_CUTSCENE)
        return;
    if (fast_dec_word_timer(&state->fifth) == 0)
        return;
    if (g_feltzin_mission_data != 0 && g_feltzin_menu_started == 0) {
        int *count;
        int previous;
        int rank;
        int reward;
        FadeToBlack(30);
        level_store_value_pair(0, (int)hud_draw_feltzin_mission_reward);
        count = &g_feltzin_challenge_data_gp[mission];
        previous = *count;
        rank = previous < 3 ? previous : 2;
        g_feltzin_menu_started = 1;
        g_feltzin_mission = mission;
        g_feltzin_menu_opened = 0;
        g_feltzin_intro_done = 0;
        reward = g_feltzin_reward_table_gp[mission][rank];
        if (g_extras_unlocked_flag != 0)
            reward *= 10;
        g_player_bolts_gp = g_player_bolts + reward;
        *count = previous + 1;
        feltzin_mission_clamp_save_counts();
        MemcardSave(0, -1);
    }
    hero_set_state_value_c(1);
    if (fast_dec_word_timer(&state->warmup) == 0) {
        unsigned int buttons = g_pad_held_flags;
        int completed = buttons & 0x40;
        if (completed) {
            g_feltzin_menu_started = 0;
            state->warmup = 5400;
            FadeToBlack(30);
            hero_set_state_value_c(0);
            state->fifth = 120;
            state->delay = 7200;
            if (g_feltzin_challenge_data_gp[0] != 0) {
                completed = g_feltzin_challenge_data[1];
                if (completed != 0 && g_feltzin_challenge_data[2] != 0)
                    g_feltzin_selected_entry = 3;
                else if (g_feltzin_challenge_data_gp[0] != 0) {
                    if (completed != 0)
                        g_feltzin_selected_entry = 2;
                    else
                        g_feltzin_selected_entry = 1;
                }
            }
            feltzin_challenge_reset(actor);
        } else if (buttons & 0x10) {
            game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 4, 0, 0);
        }
    } else {
        state->warmup = 600;
    }
}
