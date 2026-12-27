#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/text.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "structs/usage_stat.h"
/* Per-frame update of a Maktar Nebula object. State 0 sets up its timers; state 1 runs a
   series of tests on its state record and two global records, calling hud_queue_hint_message,
   subtitle_request_voice_line and TriggerSubtitleInCuboid with the ids listed below.

   `base` is one local for the flags record and the first two blocks on g_subtitle_history. Holding
   several values gives it the references and live length that win $s0 over `s`; separate
   locals, or one local holding one address throughout, leave `s` in $s0. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "pvars/hint_trigger.h"
#include "structs/levels/hint_trigger_update.h"
extern char g_subtitle_state_l02[];
extern u8 g_game_flag_table[];
extern UsageStat g_subtitle_history[];
extern UsageStat g_progress_statistics[];
extern u32 g_current_map_index[] __attribute__((sda));
extern u32 g_frame_counter[] __attribute__((sda));
extern u32 timer_sda SDATA(D_001A7390);
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern int g_spherical_world_l02 MACRO_ADDR;
extern int unlock_sda SDATA(D_L02_001A9010);
extern Moby *g_moby_pool_start_l02 MACRO_ADDR;
extern char *objects_sda SDATA(D_L02_001B359C);
extern Cuboid *g_cuboids_l02 MACRO_ADDR;
extern int g_level_frame_count_l02 MACRO_ADDR;
extern int arena_is_challenge_running(void *),chainblade_is_state_active(void *);
/* Watches how the player is doing and shows a help hint or message when the player seems stuck and has not seen it recently. Update handler of moby class 3108. */
void hint_trigger_update(Moby *moby) {
    HintTriggerVars *hints=moby->pvars;

    switch(moby->state) { default: return; case 0: {
        moby->update_dist=255; hints->unk_60=0;hints->unk_64=0;hints->unk_50=0;hints->unk_90=0;
        hints->unk_94=1200;hints->value2_c=180;hints->unk_98=600;
        moby_set_state(moby,1,-1);
    break; } case 1: {
        HintHistory *base;
        int mode=level_get_table_entry_short(2);
        if(mode==2 && level_get_table_entry_short(0)!=mode) {
            base=(HintHistory *)g_game_flag_table;
            if(!(((u8 *)base)[PROGRESS_LEVEL_HINTS_B]&4) && IsPointInCuboid(g_hero.motion.pos,hints->value9_c) && (g_frame_counter[0]-g_progress_statistics[38].last_time>432000 || !g_progress_statistics[38].count)) {
                ((u8 *)base)[PROGRESS_LEVEL_HINTS_B]|=4;hud_queue_hint_message(TEXT_MISSION_LIST_HELP,0x93);
            }
        }
        base=&g_subtitle_history;
        if(((UsageStat *)base)[20].count<65535) {
            if(g_item_owned_flags[ITEM_TRACTOR_BEAM]) ((UsageStat *)base)[20].count=65535;
            else if(IsPointInCuboid(g_hero.motion.pos,*(int *)(hints))) {
                if(((UsageStat *)base)[20].count) {
                    if(timer_sda-((UsageStat *)base)[20].last_time>1080 || !((UsageStat *)base)[20].last_time)subtitle_request_voice_line(0x9bd,0x14);
                    else if(((UsageStat *)base)[20].last_time<timer_sda)((UsageStat *)base)[20].last_time=timer_sda;
                } else {
                    ((UsageStat *)base)[20].count++; if(((UsageStat *)base)[20].last_time<timer_sda)((UsageStat *)base)[20].last_time=timer_sda;
                    ((UsageStat *)base)[20].level_mask=(((UsageStat *)base)[20].level_mask|(1<<g_current_map_index[0]))|0x80000000;
                }
            }
        }
        if(g_spherical_world_l02 && !*(int *)(g_subtitle_state_l02) && *(int *)((u8 *)g_subtitle_state_l02 + 0x24)==-1) {
            base=&g_subtitle_history;
            if((s32)((UsageStat *)base)[28].level_mask >= 0)subtitle_request_voice_line(0x9c5,0x1c);
            if(((UsageStat *)base)[28].last_time+((UsageStat *)base)[28].hold_frames>=g_frame_counter[0]-2) {
                int count = ((UsageStat *)base)[28].hold_frames+1;
                ((UsageStat *)base)[28].hold_frames=count;
                if((count&0xffff)>=3600){subtitle_request_voice_line(0x9c5,0x1c);((UsageStat *)base)[28].hold_frames=0;}
            } else {if(((UsageStat *)base)[28].last_time<g_frame_counter[0])((UsageStat *)base)[28].last_time=g_frame_counter[0];((UsageStat *)base)[28].hold_frames=0;}
        }
        TriggerSubtitleInCuboid(0x9bf,0x16,2,hints->unk_10,hints->unk_14);
        if(g_subtitle_history[24].count<65535) {
            if(g_progress_statistics[7].count>=3 || IsPointInCuboid(g_hero.motion.pos,hints->unk_24))g_subtitle_history[24].count=65535;
            else if(IsPointInCuboid(g_hero.motion.pos,hints->unk_20)) {
                if(timer_sda-g_subtitle_history[24].last_time>1080 || !g_subtitle_history[24].last_time)subtitle_request_voice_line(0x9c1,0x18);
                else if(g_subtitle_history[24].last_time<timer_sda)g_subtitle_history[24].last_time=timer_sda;
            }
        }
        TriggerSubtitleInCuboid(0x9c2,0x19,1,hints->unk_30,hints->unk_34);
        if(!g_subtitle_history[26].count) {
            if(!hints->value3_c && unlock_sda)hints->value3_c=1;
            if(g_item_owned_flags[ITEM_ELECTROLYZER])g_subtitle_history[26].count=65535;
            if(hints->value3_c && IsPointInCuboid(g_hero.motion.pos,hints->unk_38))subtitle_request_voice_line(0x9c3,0x1a);
        }
        TriggerSubtitleInCuboid(0x9c4,0x1b,0,hints->unk_44,-1);
        if(arena_is_challenge_running(&g_moby_pool_start_l02[hints->unk_68])) {
            if(fast_dec_word_timer(&hints->unk_94) && (((g_game_flag_table[PROGRESS_LEVEL_HINTS_C]>>g_current_map_index[0])^1)&1)) {
                if(!g_progress_statistics[20].count || g_frame_counter[0]-g_progress_statistics[20].last_time>42000)hud_queue_hint_message(TEXT_QUICK_SELECT_HELP,0x20);
                g_game_flag_table[PROGRESS_LEVEL_HINTS_C]|=1<<g_current_map_index[0];
            }
            if(chainblade_is_state_active(&g_moby_pool_start_l02[hints->value6_c]) && (!g_progress_statistics[37].count || g_frame_counter[0]-g_progress_statistics[37].last_time>72000) && fast_dec_word_timer(&hints->unk_98) && (s32)g_subtitle_history[58].level_mask >= 0)subtitle_request_voice_line(0x9e3,0x3a);
        }
        if(g_spherical_world_l02) {
            if(IsPointInCuboid(g_hero.motion.pos,hints->value4_c) && !g_subtitle_history[29].count) {hud_queue_hint_message(TEXT_MAP_HELP,0x1d);hints->unk_90=216000;}
            if(fast_dec_word_timer(&hints->unk_90)){hud_queue_hint_message(TEXT_MAP_HELP,0x1d);hints->unk_90=216000;}
            if(g_frame_counter[0]-g_progress_statistics[35].last_time<60)hints->unk_90=216000;
        }
        if(IsPointInCuboid(g_hero.motion.pos,hints->unk_78) && (!g_progress_statistics[37].count || g_frame_counter[0]-g_progress_statistics[37].last_time>72000) && !g_game_flag_table[PROGRESS_LOCK_ON_HINT_MAKTAR] && (s32)g_subtitle_history[58].level_mask >= 0)subtitle_request_voice_line(0x9e3,0x3a);
        if(IsPointInCuboid(g_hero.motion.pos,hints->unk_38))g_game_flag_table[PROGRESS_LOCK_ON_HINT_MAKTAR]=1;
        if(g_item_owned_flags[ITEM_TRACTOR_BEAM])TriggerSubtitleInCuboid(0x9f1,0x48,2,hints->value7_c,-1);
        if(g_level_frame_count_l02<3 && g_item_owned_flags[ITEM_ELECTROLYZER] && !moby_is_switched_on(objects_sda+(hints->unk_88<<8)) && IsPointInCuboid(g_hero.motion.pos,hints->unk_80)) {
            Cuboid *q;
            state_set_flag_one();q=&g_cuboids_l02[hints->unk_84];hero_reset_position_and_direction(q->position,q->rotation,0,1);
        }
        if(IsPointInCuboid(g_hero.motion.pos,hints->unk_28)) {
            if(g_frame_counter[0]-g_subtitle_history[130].last_time>120 || !g_subtitle_history[130].last_time)subtitle_request_voice_line(0xa2b,0x82);
            else if(g_subtitle_history[130].last_time<g_frame_counter[0])g_subtitle_history[130].last_time=g_frame_counter[0];
        }
    }
    }
}
