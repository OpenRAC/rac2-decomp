#include "common.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "pvars/hrugis_finish_mission_reward.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/hero.h"
#include "game/audio.h"

/* The owner record keeps its effect slot at +0x270. */
typedef struct { u8 pad[0x270]; s32 effect; } RewardOwnerState;

extern Moby *g_moby_pool_start_l10;
extern s32 g_current_game_mode_l10;
extern UiState *g_ui_l10 __attribute__((sda));
extern s32 g_reward_active_flag __attribute__((sda));
/* Completion counts per kind: retail reads count 0 and the kind-indexed count through
   $gp and counts 1 and 2 with absolute addresses, so the table has both views. */
extern s32 g_feltzin_challenge_data_l10[] __attribute__((sda));
extern s32 g_mission_completion_counts_gp[] SDATA(D_L10_001B1390);
/* Reward per kind and capped count. */
extern s32 g_reward_table_first_gp[][3] SDATA(D_L10_001B1448);
extern s32 g_reward_kind;
extern s32 g_feltzin_menu_opened_l10 __attribute__((sda));
extern s32 g_feltzin_intro_done_l10 __attribute__((sda));
extern s32 g_player_bolts;
extern u8 g_challenge_mode_count;
extern s32 g_feltzin_selected_entry_l10 __attribute__((sda));

extern s32 hud_draw_reward_panel_l10(void);
extern void mission_store_completion_counts(void);
extern void hrugis_reset_mission_state(u8 *);

/* Stops the owner's effect. Unless state g_current_game_mode_l10 is 2, once fast_dec_word_timer(s + 0x58)
   reports done, the first pass with g_ui_l10 set adds the kind's reward (times 10
   when g_challenge_mode_count is set) to g_player_bolts and counts the run. Then, once
   fast_dec_word_timer(s + 0x40) reports done, pad bit 0x40 (g_pad_state.pressed) grades the runs 1..3
   into g_feltzin_selected_entry_l10 and calls hrugis_reset_mission_state, and bit 0x10 calls
   game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 4, 0, 0). One variable, tmp, holds the state and later the 0x40
   test: retail allocates it that way (the test in $v1, the pad word kept in $v0). */
void hrugis_finish_mission_reward(Moby *obj, s32 kind) {
    HrugisFinishMissionRewardVars *s = obj->pvars;
    Moby *owner_moby = &g_moby_pool_start_l10[s->linked_moby];
    RewardOwnerState *os = owner_moby->pvars;
    s32 id = os->effect;
    s32 completed_count, reward, tmp, capped;
    u8 multiplier;

    if (id != -1) {
        if (g_sound_state.voices[id].moby == owner_moby && g_sound_state.voices[id].state)
            snd_stop_voice(id);
    }
    os->effect = -1;
    tmp = g_current_game_mode_l10;
    if (tmp == 2)
        return;
    if (!fast_dec_word_timer(&s->timer_58))
        return;
    if (g_ui_l10 && !g_reward_active_flag) {
        FadeToBlack(30);
        level_store_value_pair(0, hud_draw_reward_panel_l10);
        completed_count = g_mission_completion_counts_gp[kind];
        capped = completed_count < 3 ? completed_count : 2;
        multiplier = g_challenge_mode_count;
        g_reward_active_flag = 1;
        g_reward_kind = kind;
        g_feltzin_menu_opened_l10 = 0;
        g_feltzin_intro_done_l10 = 0;
        reward = g_reward_table_first_gp[kind][capped];
        if (multiplier)
            reward *= 10;
        g_mission_completion_counts_gp[kind] = completed_count + 1;
        g_player_bolts = g_player_bolts + reward;
        mission_store_completion_counts();
        MemcardSave(0, -1);
    }
    space_set_ship_stopped(1);
    if (!fast_dec_word_timer(&s->timer_40)) {
        tmp = g_pad_state.pressed & PAD_CROSS;
        if (tmp) {
            g_reward_active_flag = 0;
            s->timer_40 = 0x278D0;
            FadeToBlack(30);
            space_set_ship_stopped(0);
            s->timer_58 = 120;
            s->unk_48 = 0x2A30;
            if (g_mission_completion_counts_gp[0] && g_feltzin_challenge_data_l10[1] && g_feltzin_challenge_data_l10[2])
                g_feltzin_selected_entry_l10 = 3;
            else if (g_mission_completion_counts_gp[0] && g_feltzin_challenge_data_l10[1])
                g_feltzin_selected_entry_l10 = 2;
            else if (g_mission_completion_counts_gp[0])
                g_feltzin_selected_entry_l10 = 1;
            hrugis_reset_mission_state(obj);
        } else if (g_pad_state.pressed & PAD_TRIANGLE)
            game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 4, 0, 0);
    } else
        s->timer_40 = 0x278D0;
}
