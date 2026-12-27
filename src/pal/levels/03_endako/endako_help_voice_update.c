#include "common.h"
#include "enums/item_id.h"
#include "enums/progress_flag.h"
#include "globals/subtitle_state.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "pal_frames.h"
#include "structs/usage_stat.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"
#include "globals/player_bolts.h"
#include "globals/help_voice_state.h"
/* endako_help_voice_update_pal, the PAL copy of endako_help_voice_update: the same C, where each frame count
 * goes through the 50 Hz scale and its limits fall by a sixth. The scale divides by a register,
 * so its zero test stays wherever the division itself is reused: both `prev < scale` arms keep
 * two tests, which is why neither timer holds the scaled value in a local as USA's does.
 *
 * Its own unit: -G8 for the $gp-relative words and -frac2-zero-ti-por (config/cflags.txt) for
 * the local quadword clear, which retail keeps as `por` + `sq`.
 *
 * Two timers decide the shape of the help tests. `scaled - prev > 100` tests the long arm first:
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
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern void endako_boss_start_area_objects_pal(void *);
extern int subtitle_request_voice_line_pal(int,int);
extern void subtitle_begin_close(void);
extern void trigger_subtitle_in_cuboid_pal(int,int,int,int,int);
extern int level_count_active_entries(void);
extern void blast_call_helper_no_args(void *);
/* Endako help voice: on start, sets up the area objects; each frame, plays the right help line
   when the hero is in one of the trigger boxes, with the timing limits scaled for 50 Hz. */
void endako_help_voice_update_pal(Moby *entity) {
    HelpVoiceVars *state = entity->pvars;
    int mode = entity->state;
    u16 *id_list;
    Moby *record;
    union { float f[4]; unsigned int q __attribute__((mode(TI))); } point;
    switch (mode) {
    case 0:
        entity->update_dist = 0xFF;
        state->unk_74 = 0;
        if (g_player_bolts.has_swingshot) {
            if (!g_game_flag_table[PROGRESS_ENDAKO_START_PASSED]) {
                Cuboid *entry;
                state_set_flag_one();
                entry = &g_cuboids_l03[0][state->reset_cuboid];
                hero_reset_position_and_direction_pal(entry->position,entry->rotation,0,1);
                hero_equip_item(ITEM_SWINGSHOT);
            }
            if (g_player_bolts.has_swingshot) {
                for(id_list=g_moby_group_lists_l03[state->condition_list];
                    (state->condition_list&255)!=255 && state->condition_list<=g_moby_group_count_l03 && id_list &&
                    ((id_list != 0 && (short)id_list[-1]>=0) || id_list==g_moby_group_lists_l03[state->condition_list]); id_list++) {
                    record = &g_moby_pool_start_l03[0][*id_list&0x7fff];
                    if(!record) break;
                    DeleteMoby(record);
                }
            }
        }
        moby_set_state(entity,1,-1);
        break;
    case 1:
        if (!g_game_flag_table[PROGRESS_ENDAKO_START_PASSED] && IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_6C))
            g_game_flag_table[PROGRESS_ENDAKO_START_PASSED] = mode;
        if (!g_game_flag_table[PROGRESS_ENDAKO_BOSS_SEEN] && IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_4C) && req_push_queue(&g_request_queue_l03,0x34)) {
            req_launch_queued(&g_request_queue_l03);
            g_game_flag_table[PROGRESS_ENDAKO_BOSS_SEEN]=1;
            cutscene_set_end_callback(endako_boss_start_area_objects_pal,entity);
        }
        if (!g_hero.vehicle_mode && IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_08)) {
            if (fast_dec_word_timer(&state->timer)) {
                subtitle_request_voice_line_pal(0x9CB,0x22);
                state->timer=500;
            }
        } else if (IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_0C)) {
            if(g_subtitle_history[34].count!=65535) {
                g_subtitle_history[34].count=65535;
                if (g_subtitle_state_l03.state || g_subtitle_state_l03.pending!=-1) {
                    if (g_subtitle_state_l03.selection==0x22) subtitle_begin_close();
                }
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_10) && !g_subtitle_state_l03.state && g_subtitle_state_l03.pending==-1) {
            u32 prev = g_subtitle_history[35].last_time;
            if (PAL_FRAMES(g_frame_counter[0]) - prev > 100) {
                subtitle_request_voice_line_pal(0x9CC,0x23);
                if (g_subtitle_history[35].last_time < PAL_FRAMES(g_frame_counter[0])) g_subtitle_history[35].last_time = PAL_FRAMES(g_frame_counter[0]);
            } else {
                if (prev < PAL_FRAMES(g_frame_counter[0])) g_subtitle_history[35].last_time = PAL_FRAMES(g_frame_counter[0]);
            }
        } else if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_14)) {
            if(g_subtitle_history[35].count!=65535) {
                g_subtitle_history[35].count=65535;
                if(g_subtitle_state_l03.state || g_subtitle_state_l03.pending!=-1) subtitle_begin_close();
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_18)) {
            if(PAL_FRAMES(g_frame_counter[0])-g_subtitle_history[36].last_time>2000) subtitle_request_voice_line_pal(0x9CD,0x24);
        } else if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_1C)) {
            g_game_flag_table[PROGRESS_ENDAKO_HINT_DONE]=1;
            g_subtitle_history[36].count=65535;
            if(g_subtitle_state_l03.state || g_subtitle_state_l03.pending!=-1) subtitle_begin_close();
        }
        if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_64) && !g_subtitle_history[123].count) {
            g_game_flag_table[PROGRESS_ENDAKO_HINT_DONE]=1;
            subtitle_request_voice_line_pal(0xA24,0x7B);
        }
        trigger_subtitle_in_cuboid_pal(0x9D3,0x2A,0,state->area_20,-1);
        if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_24) && ((g_game_flag_table[PROGRESS_DOORS_OPENED] ^ 1) & 1)) {
            u32 prev=g_subtitle_history[131].last_time;
            if(PAL_FRAMES(g_frame_counter[0])-prev>900 || !prev) subtitle_request_voice_line_pal(0xA2C,0x83);
            else if(prev<PAL_FRAMES(g_frame_counter[0])) g_subtitle_history[131].last_time=PAL_FRAMES(g_frame_counter[0]);
        }
        trigger_subtitle_in_cuboid_pal(0x9D5,0x2C,0,state->area_40,-1);
        trigger_subtitle_in_cuboid_pal(0x9E5,0x3C,2,state->area_54,-1);
        if(IsPointInCuboid(g_hero.motion.pos,state->exclude)) g_subtitle_history[43].count=65535;
        else if(IsPointInCuboid(g_hero.motion.pos,state->area_28)) {
            if(g_hero.state.current==HERO_STATE_GRAPPLE_SHOOT && g_hero.state_timer==1) ++state->grapple_count;
            if(state->grapple_count>=3 && g_hero.state.current==HERO_STATE_GRAPPLE_SHOOT) subtitle_request_voice_line_pal(0x9D4,0x2B);
        }
        if(g_hero.motion.pos[2]<155.5f) {
            point.q = 0;
            point.f[0]=400.0f;
            point.f[1]=222.0f;
            point.f[2]=155.0f;
            if(fast_vec_dist(g_hero.motion.pos,point.f)<24.0f) g_subtitle_history[37].last_time=0;
        }
        trigger_subtitle_in_cuboid_pal(0x9CE,0x25,1,state->area_28,state->exclude);
        trigger_subtitle_in_cuboid_pal(0x9CE,0x25,3,state->area_28,state->exclude);
        if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_7C)) {
            if(!g_progress_statistics[20].count || PAL_FRAMES(g_frame_counter[0])-g_progress_statistics[20].last_time>60000) {
                u32 seen = g_subtitle_history[32].level_mask & (1 << g_current_map_index);
                if (!seen) subtitle_request_voice_line_pal(0x9C9,0x20);
            }
        }
        if(!g_player_bolts.challenge_mode_count && g_level_frame_count_l03>0 && !(g_level_frame_count_l03&0x7F) && !g_unlocked_feltzin_system[0] && !level_count_active_entries()) {
            u32 count = g_subtitle_history[138].count;
            if (count < 3) {
                if (!count && IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_78)) subtitle_request_voice_line_pal(0xA33,0x8A);
                else if (PAL_FRAMES(g_frame_counter[0]) - g_subtitle_history[138].last_time > 30000) subtitle_request_voice_line_pal(0xA33,0x8A);
            }
        }
        if(PAL_FRAMES(g_frame_counter[0])-g_progress_statistics[9].last_time>90000 && IsPointInCuboid(g_hero.motion.pos,state->cuboid_index_78)) {
            u32 seen = g_subtitle_history[12].level_mask & (1 << g_current_map_index);
            if (!seen) subtitle_request_voice_line_pal(0x9B5,0xC);
        }
        break;
    }
    if(g_help_voice_draw_flag) gfx_add_draw_callback_first(blast_call_helper_no_args,entity);
}
