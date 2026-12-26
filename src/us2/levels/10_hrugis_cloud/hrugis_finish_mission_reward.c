#include "common.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/hero.h"

#include "pvars/hrugis_finish_mission_reward.h"
#include "structs/moby.h"

typedef struct { u8 pad[0x270]; s32 effect; } RewardOwnerState;
extern u8 *g_moby_pool_base;
extern u8 g_effect_l10_record_table[];
extern s32 g_mission_reward_state;
extern s32 g_hud_sprite_table_base __attribute__((sda));
extern s32 g_reward_active_flag __attribute__((sda));
extern s32 g_mission_completion_counts[] __attribute__((sda));
extern s32 g_mission_completion_counts_gp[] SDATA(D_L10_001B1390);
extern s32 g_reward_table_first_gp[][3] SDATA(D_L10_001B1448);
extern s32 g_reward_kind;
extern s32 g_hud_state_flag __attribute__((sda));
extern s32 g_hud_setup_done __attribute__((sda));
extern s32 g_player_bolts;
extern u8 g_extras_unlocked_flag;
extern s32 g_selected_mission_index __attribute__((sda));
extern void level_store_value_pair_us2(s32, void *);
extern s32 menu_draw_reward_panel_us2(void);
extern void mission_store_completion_counts(void);
extern void hrugis_reset_mission_state(u8 *);

/* Stops the owner's effect. Unless state g_mission_reward_state is 2, once fast_dec_word_timer(s + 0x58)
   reports done, the first pass with g_hud_sprite_table_base set adds the kind's reward (times 10
   when g_extras_unlocked_flag is set) to g_player_bolts and counts the run. Then, once
   fast_dec_word_timer(s + 0x40) reports done, pad bit 0x40 (g_pad_state.pressed) grades the runs 1..3
   into g_selected_mission_index and calls hrugis_reset_mission_state, and bit 0x10 calls
   game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 4, 0, 0). One variable, tmp, holds the state and later the 0x40
   test: retail allocates it that way (the test in $v1, the pad word kept in $v0). */
void hrugis_finish_mission_reward_us2(Moby *obj, s32 kind) {
    HrugisFinishMissionRewardVars *s = obj->pvars;
    Moby *other = g_moby_pool_base + s->linked_moby * 256;
    RewardOwnerState *os = other->pvars;
    s32 id = os->effect;
    s32 n, reward, tmp, capped;
    u8 multiplier;

    if (id != -1) {
        u8 *p = g_effect_l10_record_table + id * 0x70;
        if (*(u8 **)(p + 0x88) == other && p[0x74])
            snd_stop_voice(id);
    }
    os->effect = -1;
    tmp = g_mission_reward_state;
    if (tmp == 2)
        return;
    if (!fast_dec_word_timer(&s->timer_58))
        return;
    if (g_hud_sprite_table_base && !g_reward_active_flag) {
        FadeToBlack(30);
        level_store_value_pair_us2(0, menu_draw_reward_panel_us2);
        n = g_mission_completion_counts_gp[kind];
        capped = n < 3 ? n : 2;
        multiplier = g_extras_unlocked_flag;
        g_reward_active_flag = 1;
        g_reward_kind = kind;
        g_hud_state_flag = 0;
        g_hud_setup_done = 0;
        reward = g_reward_table_first_gp[kind][capped];
        if (multiplier)
            reward *= 10;
        g_mission_completion_counts_gp[kind] = n + 1;
        g_player_bolts = g_player_bolts + reward;
        mission_store_completion_counts();
        MemcardSave(0, -1);
    }
    hero_set_state_value_c(1);
    if (!fast_dec_word_timer(&s->timer_40)) {
        tmp = g_pad_state.pressed & PAD_CROSS;
        if (tmp) {
            g_reward_active_flag = 0;
            s->timer_40 = 0x278D0;
            FadeToBlack(30);
            hero_set_state_value_c(0);
            s->timer_58 = 120;
            s->unk_48 = 0x2A30;
            if (g_mission_completion_counts_gp[0] && g_mission_completion_counts[1] && g_mission_completion_counts[2])
                g_selected_mission_index = 3;
            else if (g_mission_completion_counts_gp[0] && g_mission_completion_counts[1])
                g_selected_mission_index = 2;
            else if (g_mission_completion_counts_gp[0])
                g_selected_mission_index = 1;
            hrugis_reset_mission_state(obj);
        } else if (g_pad_state.pressed & PAD_TRIANGLE)
            game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 4, 0, 0);
    } else
        s->timer_40 = 0x278D0;
}
