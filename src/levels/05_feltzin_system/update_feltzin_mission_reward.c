#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateFeltzinMissionRewardVars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x18];
    /* 0x40 */ s32 timer_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x10];
    /* 0x58 */ s32 timer_58;
} UpdateFeltzinMissionRewardVars;

extern u8 *g_feltzin_target_mobys;
extern SoundVoices g_sound_state;
extern int g_game_mode_a;
extern int g_feltzin_mission_data __attribute__((sda));
extern int g_feltzin_menu_started __attribute__((sda));
extern int g_feltzin_challenge_data[] MACRO_ADDR;
extern int D_L05_001B1350_gp[] SDATA(D_L05_001B1350);
extern int g_feltzin_reward_table[][3];
extern int D_L05_001B13F8_gp[][3] SDATA(D_L05_001B13F8);
extern int g_feltzin_menu_opened __attribute__((sda));
extern int g_feltzin_intro_done __attribute__((sda));
extern int g_feltzin_selected_entry __attribute__((sda));
extern int g_feltzin_mission;
extern u8 g_extras_unlocked_flag;
extern int g_player_bolts;
extern int D_001A79F8_gp SDATA(D_001A79F8);
extern unsigned int g_pad_held_flags;
extern void snd_stop_voice(int);
extern int fast_dec_word_timer(void *);
extern void FadeToBlack(int);
extern void level_store_value_pair(int, int);
extern int hud_draw_feltzin_mission_reward(void);
extern void feltzin_mission_clamp_save_counts(void);
extern int MemcardSave(int, int);
extern void hero_set_state_value_c(int);
/* Independent sibling retail callers pass the same actor to this reset. */
extern void feltzin_challenge_reset(void *);
extern int request_begin_slot(int, int, int, int, u8 *);

typedef struct { u8 pad[0x270]; int id; } MissionState;

/* Once per mission slot: pays the bolt reward for this completion (the table's column is capped
   at the third, times ten when D_001A7A0A is set), then waits for the prompt's buttons. */
void UpdateFeltzinMissionReward(Moby *actor, int mission)
{
    UpdateFeltzinMissionRewardVars *state = actor->pvars;
    Moby *owner = g_feltzin_target_mobys + (state->unk_24 << 8);
    MissionState *ownerState = owner->pvars;
    int sound = ownerState->id;
    if (sound != -1) {
        VoicePoolRow *record = VOICE_ROW(sound);
        if ((u8 *)record->voice.moby == owner && record->voice.state != VOICE_FREE)
            snd_stop_voice(sound);
    }
    ownerState->id = -1;
    if (g_game_mode_a == 2)
        return;
    if (fast_dec_word_timer(&state->timer_58) == 0)
        return;
    if (g_feltzin_mission_data != 0 && g_feltzin_menu_started == 0) {
        int *count;
        int previous;
        int rank;
        int reward;
        FadeToBlack(30);
        level_store_value_pair(0, (int)hud_draw_feltzin_mission_reward);
        count = &D_L05_001B1350_gp[mission];
        previous = *count;
        rank = previous < 3 ? previous : 2;
        g_feltzin_menu_started = 1;
        g_feltzin_mission = mission;
        g_feltzin_menu_opened = 0;
        g_feltzin_intro_done = 0;
        reward = D_L05_001B13F8_gp[mission][rank];
        if (g_extras_unlocked_flag != 0)
            reward *= 10;
        D_001A79F8_gp = g_player_bolts + reward;
        *count = previous + 1;
        feltzin_mission_clamp_save_counts();
        MemcardSave(0, -1);
    }
    hero_set_state_value_c(1);
    if (fast_dec_word_timer(&state->timer_40) == 0) {
        unsigned int buttons = g_pad_held_flags;
        int completed = buttons & 0x40;
        if (completed) {
            g_feltzin_menu_started = 0;
            state->timer_40 = 5400;
            FadeToBlack(30);
            hero_set_state_value_c(0);
            state->timer_58 = 120;
            state->unk_44 = 7200;
            if (D_L05_001B1350_gp[0] != 0) {
                completed = g_feltzin_challenge_data[1];
                if (completed != 0 && g_feltzin_challenge_data[2] != 0)
                    g_feltzin_selected_entry = 3;
                else if (D_L05_001B1350_gp[0] != 0) {
                    if (completed != 0)
                        g_feltzin_selected_entry = 2;
                    else
                        g_feltzin_selected_entry = 1;
                }
            }
            feltzin_challenge_reset(actor);
        } else if (buttons & 0x10) {
            request_begin_slot(3, 1, 4, 0, 0);
        }
    } else {
        state->timer_40 = 600;
    }
}
