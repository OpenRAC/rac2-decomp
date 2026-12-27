#include "common.h"
#include "enums/item_id.h"
#include "enums/progress_flag.h"
#include "globals/subtitle_state.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/usage_stat.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"
#include "globals/player_bolts.h"
#include "globals/help_voice_state.h"
/* endako_help_voice_update needs its own unit: -G8 for the $gp-relative words and -frac2-zero-ti-por
 * (config/cflags.txt) for the local quadword clear, which retail keeps as `por` + `sq`.
 *
 * Two timers decide the shape of the help tests. `now - prev > 120` tests the long arm first:
 * the arm's cross-jumped tail then ends in a jump to a label where v0 is live, so reorg annuls
 * the `bnel` slot. The history[138] test is `!count && near`, else the timer, as near's failure
 * reaches the timer test in retail.
 */
#include "pvars/help_voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern u8 g_game_flag_table[];
extern UsageStat g_progress_statistics[];
extern UsageStat g_subtitle_history[];
extern SubtitleState g_subtitle_state_l03;
extern RequestQueue g_request_queue_l03;
extern Cuboid *g_cuboids_l03[] __attribute__((sda));
extern Moby *g_moby_pool_start_l03[] __attribute__((sda));
extern u16 *g_moby_group_lists_l03[];
extern int g_moby_group_count_l03 __attribute__((sda));
extern int g_help_voice_draw_flag __attribute__((sda));
extern u32 g_frame_counter[] __attribute__((sda));
extern int g_current_map_index;
extern int g_level_frame_count_l03 __attribute__((nosda));
extern PlayerBolts g_player_bolts __attribute__((sda));
extern u8 g_unlocked_feltzin_system[] __attribute__((sda));
extern void endako_boss_start_area_objects(void *);
extern void subtitle_begin_close(void);
extern int level_count_active_entries(void);
extern void blast_call_helper_no_args(void *);
/* Per-frame update of moby class 3109: at Endako it watches where the hero is and starts the right help voice-over lines. */
void endako_help_voice_update(Moby *moby) {
    HelpVoiceVars *vars = moby->pvars;
    int moby_state = moby->state;
    u16 *id_cursor;
    Moby *record;
    union { float f[4]; unsigned int q __attribute__((mode(TI))); } point;
    switch (moby_state) {
    case 0:
        moby->update_dist = 0xFF;
        vars->unk_74 = 0;
        if (g_player_bolts.has_swingshot) {
            if (!g_game_flag_table[PROGRESS_ENDAKO_START_PASSED]) {
                Cuboid *reset_point;
                state_set_flag_one();
                reset_point = &g_cuboids_l03[0][vars->reset_cuboid];
                hero_reset_position_and_direction(reset_point->position,reset_point->rotation,0,1);
                hero_equip_item(ITEM_SWINGSHOT);
            }
            if (g_player_bolts.has_swingshot) {
                for(id_cursor=g_moby_group_lists_l03[vars->condition_list];
                    (vars->condition_list&255)!=255 && vars->condition_list<=g_moby_group_count_l03 && id_cursor &&
                    ((id_cursor != 0 && (short)id_cursor[-1]>=0) || id_cursor==g_moby_group_lists_l03[vars->condition_list]); id_cursor++) {
                    record = &g_moby_pool_start_l03[0][*id_cursor&0x7fff];
                    if(!record) break;
                    DeleteMoby(record);
                }
            }
        }
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (!g_game_flag_table[PROGRESS_ENDAKO_START_PASSED] && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_6C))
            g_game_flag_table[PROGRESS_ENDAKO_START_PASSED] = moby_state;
        if (!g_game_flag_table[PROGRESS_ENDAKO_BOSS_SEEN] && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_4C) && req_push_queue(&g_request_queue_l03,0x34)) {
            req_launch_queued(&g_request_queue_l03);
            g_game_flag_table[PROGRESS_ENDAKO_BOSS_SEEN]=1;
            cutscene_set_end_callback(endako_boss_start_area_objects,moby);
        }
        if (!g_hero.vehicle_mode && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_08)) {
            if (fast_dec_word_timer(&vars->timer)) {
                subtitle_request_voice_line(0x9CB,0x22);
                vars->timer=600;
            }
        } else if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_0C)) {
            if(g_subtitle_history[34].count!=65535) {
                g_subtitle_history[34].count=65535;
                if (g_subtitle_state_l03.state || g_subtitle_state_l03.pending!=-1) {
                    if (g_subtitle_state_l03.selection==0x22) subtitle_begin_close();
                }
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_10) && !g_subtitle_state_l03.state && g_subtitle_state_l03.pending==-1) {
            u32 now = g_frame_counter[0], prev = g_subtitle_history[35].last_time;
            if (now - prev > 120) {
                subtitle_request_voice_line(0x9CC,0x23);
                if (g_subtitle_history[35].last_time < g_frame_counter[0]) g_subtitle_history[35].last_time = g_frame_counter[0];
            } else {
                if (prev < now) g_subtitle_history[35].last_time = now;
            }
        } else if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_14)) {
            if(g_subtitle_history[35].count!=65535) {
                g_subtitle_history[35].count=65535;
                if(g_subtitle_state_l03.state || g_subtitle_state_l03.pending!=-1) subtitle_begin_close();
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_18)) {
            if(g_frame_counter[0]-g_subtitle_history[36].last_time>2400) subtitle_request_voice_line(0x9CD,0x24);
        } else if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_1C)) {
            g_game_flag_table[PROGRESS_ENDAKO_HINT_DONE]=1;
            g_subtitle_history[36].count=65535;
            if(g_subtitle_state_l03.state || g_subtitle_state_l03.pending!=-1) subtitle_begin_close();
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_64) && !g_subtitle_history[123].count) {
            g_game_flag_table[PROGRESS_ENDAKO_HINT_DONE]=1;
            subtitle_request_voice_line(0xA24,0x7B);
        }
        TriggerSubtitleInCuboid(0x9D3,0x2A,0,vars->area_20,-1);
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_24) && ((g_game_flag_table[PROGRESS_DOORS_OPENED] ^ 1) & 1)) {
            u32 now=g_frame_counter[0], prev=g_subtitle_history[131].last_time;
            if(now-prev>1080 || !prev) subtitle_request_voice_line(0xA2C,0x83);
            else if(prev<now) g_subtitle_history[131].last_time=now;
        }
        TriggerSubtitleInCuboid(0x9D5,0x2C,0,vars->area_40,-1);
        TriggerSubtitleInCuboid(0x9E5,0x3C,2,vars->area_54,-1);
        if(IsPointInCuboid(g_hero.motion.pos,vars->exclude)) g_subtitle_history[43].count=65535;
        else if(IsPointInCuboid(g_hero.motion.pos,vars->area_28)) {
            if(g_hero.state.current==HERO_STATE_GRAPPLE_SHOOT && g_hero.state_timer==1) ++vars->grapple_count;
            if(vars->grapple_count>=3 && g_hero.state.current==HERO_STATE_GRAPPLE_SHOOT) subtitle_request_voice_line(0x9D4,0x2B);
        }
        if(g_hero.motion.pos[2]<155.5f) {
            point.q = 0;
            point.f[0]=400.0f;
            point.f[1]=222.0f;
            point.f[2]=155.0f;
            if(fast_vec_dist(g_hero.motion.pos,point.f)<24.0f) g_subtitle_history[37].last_time=0;
        }
        TriggerSubtitleInCuboid(0x9CE,0x25,1,vars->area_28,vars->exclude);
        TriggerSubtitleInCuboid(0x9CE,0x25,3,vars->area_28,vars->exclude);
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_7C)) {
            if(!g_progress_statistics[20].count || g_frame_counter[0]-g_progress_statistics[20].last_time>72000) {
                u32 seen = g_subtitle_history[32].level_mask & (1 << g_current_map_index);
                if (!seen) subtitle_request_voice_line(0x9C9,0x20);
            }
        }
        if(!g_player_bolts.challenge_mode_count && g_level_frame_count_l03>0 && !(g_level_frame_count_l03&0x7F) && !g_unlocked_feltzin_system[0] && !level_count_active_entries()) {
            u32 count = g_subtitle_history[138].count;
            if (count < 3) {
                if (!count && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_78)) subtitle_request_voice_line(0xA33,0x8A);
                else if (g_frame_counter[0] - g_subtitle_history[138].last_time > 36000) subtitle_request_voice_line(0xA33,0x8A);
            }
        }
        if(g_frame_counter[0]-g_progress_statistics[9].last_time>108000 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_78)) {
            u32 seen = g_subtitle_history[12].level_mask & (1 << g_current_map_index);
            if (!seen) subtitle_request_voice_line(0x9B5,0xC);
        }
        break;
    }
    if(g_help_voice_draw_flag) gfx_add_draw_callback_first(blast_call_helper_no_args,moby);
}
