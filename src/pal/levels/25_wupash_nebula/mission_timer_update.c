#include "common.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/text.h"
#include "structs/pad.h"
#include "globals/hud_state_data.h"
#include "structs/usage_stat.h"
/* mission_timer_update_pal, the PAL copy of mission_timer_update: the same C, where rename subtitle_request_voice_line becomes subtitle_request_voice_line_pal; rename level_store_value_pair becomes level_store_value_pair_pal; rename ship_start_transition becomes ship_start_transition_pal; rename level_offer_entries_ptr becomes level_offer_entries_ptr_pal. */
/* mission_timer_update_pal, the level's mission update (setup, timer, completion).
   The function lives in its own small-data unit; its callees level_offer_entries_ptr_pal, 00376FE0 and
   00377608 are in level_offer_entries_ptr.c and really return void.

   The timer y passes through label_y, the HUD label idiom (see its comment, and
   hud_draw_fading_icon_pairs.c). Its tests leave no instruction but keep the 1 in $s2 and decide
   the registers of the later quadword clears. Case 1 sets active = 1 again before
   level_select_random_object: retail sets $s2 there (addiu s2,zero,1 at +0x158). The countdown from six is
   in retail too (its backward branch and padding). */
#include "pvars/mission_timer.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/vehicles.h"

extern HudStateData g_level_challenge_state_l25;
extern UsageStat g_subtitle_history[];
extern char *g_mission_moby __attribute__((sda));
extern int g_hud_icon_a __attribute__((sda)), g_hud_icon_b __attribute__((sda));
extern int g_hud_icon_c __attribute__((sda)), g_mission_timer_active __attribute__((sda));
extern int g_mission_transition_start __attribute__((sda)), g_mission_transition_end __attribute__((sda));
extern int g_mission_family_mobys_removed __attribute__((sda));

extern int g_mission_timer_reset_value MACRO_ADDR, g_level_frame_count_l25 MACRO_ADDR;
extern int g_moby_pool_start_l25 MACRO_ADDR;
extern UiState *g_ui_l25 MACRO_ADDR;
extern float g_hud_scale_l25 MACRO_ADDR;
extern unsigned char g_mission_active_flag MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern int moby_tick_death_timer(char *,int);
extern int subtitle_request_voice_line_pal(int,int);
extern int DrawWupashCombatHud(void);
extern void level_store_value_pair_pal(int,void *);
extern void ship_start_transition_pal(void *,void *,int);

extern void level_offer_entries_ptr_pal(u8 *);
extern void level_offer_entries_float(u8 *, f32);
extern void level_offer_entries_float_alt(u8 *, f32);

extern int g_hud_mode_l25;

/* label_y, the HUD label idiom (accepted 7 November 2026; one shared definition, `active` the
   literal 1 at every call). Its tests do not change the result: flow deletes their stores and
   jump2 their jumps, but only after allocation and both scheduling passes. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l25;
    float scaled = value * scale + half;
    int result = scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}

/* The level's mission update (setup, timer, completion) (PAL). */
void mission_timer_update_pal(Moby *mission_moby)
{
    MissionTimerVars *vars = mission_moby->pvars;
    float target_pos_a[4] __attribute__((aligned(16)));
    float target_pos_b[4] __attribute__((aligned(16)));
    float cam_pos[4] __attribute__((aligned(16)));
    float cam_look_at[4] __attribute__((aligned(16)));
    int wait_counter;
    int active = 1;
    switch (mission_moby->state) {
    case 0:
        
        g_level_challenge_state_l25.scale=8.0f;
        g_level_challenge_state_l25.death_callback=moby_tick_death_timer;
        g_mission_moby=mission_moby;
        g_hud_icon_a=0; g_hud_icon_b=0;
        g_hud_icon_c=0; g_mission_timer_active=0;
        mission_moby->draw_dist=0x1ff; mission_moby->update_dist=0xff; mission_moby->state=1;
        vars->timer_2C=125; vars->time_left=250;
        vars->warning_time=150; vars->timer_34=600; vars->is_warning=0;
        g_level_challenge_state_l25.health=(float *)vars->health_source;
        g_level_challenge_state_l25.enabled=1;
        g_mission_timer_reset_value=450;
        g_level_challenge_state_l25.owner=mission_moby;
        if (g_hero.moby) g_hero.moby->flags|=0x41;
    case 1:
        
        if (!g_subtitle_history[109].count) subtitle_request_voice_line_pal(0xa16,0x6d);
        
        if (fast_dec_word_timer(&vars->timer_34)) g_level_challenge_state_l25.timer_visible=0;
        else g_level_challenge_state_l25.timer_visible=1;
        active = 1;
        level_select_random_object();
        level_store_pair_with_increment(label_y(mission_moby, -224.0f, g_hud_scale_l25, 0.5f, 1),2);
        qcopy(mission_moby->position,(void *)((vars->entity_index<<8) + g_moby_pool_start_l25 + 0x10));
        if (g_pad_state.pressed&PAD_TRIANGLE) snd_play_from_class_bank(0,0,mission_moby,0xeee);
        if (g_ui_l25 && !g_mission_timer_active) {
            level_store_value_pair_pal(0,DrawWupashCombatHud);
            g_mission_timer_active=active;
        }
        /* Retail executes this counted wait before reading the &g_level_challenge_state_l25 state:
           6, decrement, padded backward bgez, decrement in its delay slot. */
        for (wait_counter=6; wait_counter>=0; wait_counter--) {}
        if (g_level_challenge_state_l25.paused || g_level_frame_count_l25<6) break;
        if (g_level_challenge_state_l25.completed<=0) {
            g_level_challenge_state_l25.timer_visible=1;
            if (!fast_dec_word_timer(&vars->timer_2C)) break;
            vars->timer_2C=450;
            ship_start_transition_pal(&g_mission_transition_start,&g_mission_transition_end,240);
            *(VecQuad *)target_pos_a=0; *(VecQuad *)target_pos_b=0;
            mission_moby->state=3;
            target_pos_a[0]=359.0f; target_pos_a[1]=440.0f; target_pos_a[2]=524.0f;
            target_pos_b[0]=403.0f; target_pos_b[1]=456.0f; target_pos_b[2]=524.0f;
            level_offer_entries_ptr_pal((u8 *)1);
            level_offer_entries_float((u8 *)target_pos_a,10.0f); level_offer_entries_float_alt((u8 *)target_pos_b,10.0f);
            *(VecQuad *)cam_look_at = *(VecQuad *)cam_pos = 0;
            cam_pos[0]=417.18f; cam_pos[1]=454.03f; cam_pos[2]=532.6f;
            cam_look_at[0]=420.93f; cam_look_at[1]=413.79f; cam_look_at[2]=534.54f;
            ship_point_camera_at_target(cam_pos,cam_look_at);
        } else {
            if (fast_dec_word_timer(&vars->timer_2C)) {
                entry_init_all_registered(); level_store_value_pair_pal(0,0);
                g_mission_active_flag=1; data_set_small_value_and_refresh(2,1);
            } else {
                if (!g_mission_family_mobys_removed) {
                    effect_remove_family_mobys(); g_mission_family_mobys_removed=1;
                }
                { u32 seen = g_subtitle_history[141].level_mask & (1 << g_current_map_index);
                if (!seen) subtitle_request_voice_line_pal(0xa36,0x8d); }
            }
        }
        break;
    case 2:
        break;
    case 3:
        
        if (!cam_is_mode_active()) {
            g_level_challenge_state_l25.timer_visible=0;
            g_level_challenge_state_l25.completed++;
            mission_moby->state=active;
        }
        break;
    }
}
