#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/progress_flag.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/ui.h"
#include "structs/usage_stat.h"
/* Per-frame update of a Maktar Nebula object. State 0 sets up its timers; state 1 runs a
   series of tests on its state record and two global records, calling hud_queue_hint_message,
   subtitle_request_voice_line_pal and trigger_subtitle_in_cuboid_pal with the ids listed below.

   `base` is one local for the flags record and the first two blocks on g_subtitle_history. Holding
   several values gives it the references and live length that win $s0 over `s`; separate
   locals, or one local holding one address throughout, leave `s` in $s0.

   hint_trigger_update_pal, the PAL copy of hint_trigger_update: the same C, where every frame
   count read from g_frame_counter is scaled to 50 Hz, PAL_FRAMES(x), including the
   values stored back, and the frame limits shrink to 5/6 (1080 to 900, 120 to 100, 1200 to
   1000, 180 to 150, 600 to 500, 3600 to 3000, 432000 to 360000, 42000 to 35000, 72000 to
   60000, 216000 to 180000; the 60 of the time1A8 test stays). Retail reads the counter through $gp (timer_sda) except in the
   countF0 and count152 blocks and the time1A8 test, which use the lui form: there it is the
   plain scalar g_frame_counter, whose fixed-scalar MEM lets sched1 lift the countF0 == 0 arm's
   load above the countF0 store (an array element, g_frame_counter[0], is in-struct and stays
   behind it). */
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
extern u32 g_frame_counter MACRO_ADDR;
extern u32 timer_sda SDATA(D_001A7390);
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern int g_spherical_world_l02 MACRO_ADDR;
extern int unlock_sda SDATA(D_L02_001A9010);
extern Moby *g_moby_pool_start_l02 MACRO_ADDR;
extern char *objects_sda SDATA(D_L02_001B359C);
extern Cuboid *g_cuboids_l02 MACRO_ADDR;
extern int g_level_frame_count_l02 MACRO_ADDR;
extern void trigger_subtitle_in_cuboid_pal(int,int,int,int,int);
extern int subtitle_request_voice_line_pal(int,int);
extern int arena_is_challenge_running(void *),chainblade_is_state_active(void *);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
void hint_trigger_update_pal(Moby *moby) {
    HintTriggerVars *hints=moby->pvars;

    switch(moby->state) { default: return; case 0: {
        moby->update_dist=255; hints->unk_60=0;hints->unk_64=0;hints->unk_50=0;hints->unk_90=0;
        hints->unk_94=1000;hints->value2_c=150;hints->unk_98=500;
        moby_set_state(moby,1,-1);
    break; } case 1: {
        HintHistory *base;
        int mode=level_get_table_entry_short(2);
        if(mode==2 && level_get_table_entry_short(0)!=mode) {
            base=(HintHistory *)g_game_flag_table;
            if(!(((u8 *)base)[PROGRESS_LEVEL_HINTS_B]&4) && IsPointInCuboid(g_hero.motion.pos,hints->value9_c) && (PAL_FRAMES(timer_sda)-g_progress_statistics[38].last_time>360000 || !g_progress_statistics[38].count)) {
                ((u8 *)base)[PROGRESS_LEVEL_HINTS_B]|=4;hud_queue_hint_message(TEXT_MISSION_LIST_HELP,0x93);
            }
        }
        base=&g_subtitle_history;
        if(((UsageStat *)base)[20].count<65535) {
            if(g_item_owned_flags[ITEM_TRACTOR_BEAM]) ((UsageStat *)base)[20].count=65535;
            else if(IsPointInCuboid(g_hero.motion.pos,*(int *)(hints))) {
                if(((UsageStat *)base)[20].count) {
                    if(PAL_FRAMES(g_frame_counter)-((UsageStat *)base)[20].last_time>900 || !((UsageStat *)base)[20].last_time)subtitle_request_voice_line_pal(0x9bd,0x14);
                    else if(((UsageStat *)base)[20].last_time<PAL_FRAMES(g_frame_counter))((UsageStat *)base)[20].last_time=PAL_FRAMES(g_frame_counter);
                } else {
                    ((UsageStat *)base)[20].count++; if(((UsageStat *)base)[20].last_time<PAL_FRAMES(g_frame_counter))((UsageStat *)base)[20].last_time=PAL_FRAMES(g_frame_counter);
                    ((UsageStat *)base)[20].level_mask=(((UsageStat *)base)[20].level_mask|(1<<g_current_map_index[0]))|0x80000000;
                }
            }
        }
        if(g_spherical_world_l02 && !*(int *)(g_subtitle_state_l02) && *(int *)((u8 *)g_subtitle_state_l02 + 0x24)==-1) {
            base=&g_subtitle_history;
            if((s32)((UsageStat *)base)[28].level_mask >= 0)subtitle_request_voice_line_pal(0x9c5,0x1c);
            if(((UsageStat *)base)[28].last_time+((UsageStat *)base)[28].hold_frames>=PAL_FRAMES(g_frame_counter)-2) {
                int count = ((UsageStat *)base)[28].hold_frames+1;
                ((UsageStat *)base)[28].hold_frames=count;
                if((count&0xffff)>=3000){subtitle_request_voice_line_pal(0x9c5,0x1c);((UsageStat *)base)[28].hold_frames=0;}
            } else {if(((UsageStat *)base)[28].last_time<PAL_FRAMES(g_frame_counter))((UsageStat *)base)[28].last_time=PAL_FRAMES(g_frame_counter);((UsageStat *)base)[28].hold_frames=0;}
        }
        trigger_subtitle_in_cuboid_pal(0x9bf,0x16,2,hints->unk_10,hints->unk_14);
        if(g_subtitle_history[24].count<65535) {
            if(g_progress_statistics[7].count>=3 || IsPointInCuboid(g_hero.motion.pos,hints->unk_24))g_subtitle_history[24].count=65535;
            else if(IsPointInCuboid(g_hero.motion.pos,hints->unk_20)) {
                if(PAL_FRAMES(timer_sda)-g_subtitle_history[24].last_time>900 || !g_subtitle_history[24].last_time)subtitle_request_voice_line_pal(0x9c1,0x18);
                else if(g_subtitle_history[24].last_time<PAL_FRAMES(timer_sda))g_subtitle_history[24].last_time=PAL_FRAMES(timer_sda);
            }
        }
        trigger_subtitle_in_cuboid_pal(0x9c2,0x19,1,hints->unk_30,hints->unk_34);
        if(!g_subtitle_history[26].count) {
            if(!hints->value3_c && unlock_sda)hints->value3_c=1;
            if(g_item_owned_flags[ITEM_ELECTROLYZER])g_subtitle_history[26].count=65535;
            if(hints->value3_c && IsPointInCuboid(g_hero.motion.pos,hints->unk_38))subtitle_request_voice_line_pal(0x9c3,0x1a);
        }
        trigger_subtitle_in_cuboid_pal(0x9c4,0x1b,0,hints->unk_44,-1);
        if(arena_is_challenge_running(&g_moby_pool_start_l02[hints->unk_68])) {
            if(fast_dec_word_timer(&hints->unk_94) && (((g_game_flag_table[PROGRESS_LEVEL_HINTS_C]>>g_current_map_index[0])^1)&1)) {
                if(!g_progress_statistics[20].count || PAL_FRAMES(timer_sda)-g_progress_statistics[20].last_time>35000)hud_queue_hint_message(TEXT_QUICK_SELECT_HELP,0x20);
                g_game_flag_table[PROGRESS_LEVEL_HINTS_C]|=1<<g_current_map_index[0];
            }
            if(chainblade_is_state_active(&g_moby_pool_start_l02[hints->value6_c]) && (!g_progress_statistics[37].count || PAL_FRAMES(timer_sda)-g_progress_statistics[37].last_time>60000) && fast_dec_word_timer(&hints->unk_98) && (s32)g_subtitle_history[58].level_mask >= 0)subtitle_request_voice_line_pal(0x9e3,0x3a);
        }
        if(g_spherical_world_l02) {
            if(IsPointInCuboid(g_hero.motion.pos,hints->value4_c) && !g_subtitle_history[29].count) {hud_queue_hint_message(TEXT_MAP_HELP,0x1d);hints->unk_90=180000;}
            if(fast_dec_word_timer(&hints->unk_90)){hud_queue_hint_message(TEXT_MAP_HELP,0x1d);hints->unk_90=180000;}
            if(PAL_FRAMES(g_frame_counter)-g_progress_statistics[35].last_time<60)hints->unk_90=180000;
        }
        if(IsPointInCuboid(g_hero.motion.pos,hints->unk_78) && (!g_progress_statistics[37].count || PAL_FRAMES(timer_sda)-g_progress_statistics[37].last_time>60000) && !g_game_flag_table[PROGRESS_LOCK_ON_HINT_MAKTAR] && (s32)g_subtitle_history[58].level_mask >= 0)subtitle_request_voice_line_pal(0x9e3,0x3a);
        if(IsPointInCuboid(g_hero.motion.pos,hints->unk_38))g_game_flag_table[PROGRESS_LOCK_ON_HINT_MAKTAR]=1;
        if(g_item_owned_flags[ITEM_TRACTOR_BEAM])trigger_subtitle_in_cuboid_pal(0x9f1,0x48,2,hints->value7_c,-1);
        if(g_level_frame_count_l02<3 && g_item_owned_flags[ITEM_ELECTROLYZER] && !moby_is_switched_on(objects_sda+(hints->unk_88<<8)) && IsPointInCuboid(g_hero.motion.pos,hints->unk_80)) {
            Cuboid *q;
            state_set_flag_one();q=&g_cuboids_l02[hints->unk_84];hero_reset_position_and_direction_pal(q->position,q->rotation,0,1);
        }
        if(IsPointInCuboid(g_hero.motion.pos,hints->unk_28)) {
            if(PAL_FRAMES(timer_sda)-g_subtitle_history[130].last_time>100 || !g_subtitle_history[130].last_time)subtitle_request_voice_line_pal(0xa2b,0x82);
            else if(g_subtitle_history[130].last_time<PAL_FRAMES(timer_sda))g_subtitle_history[130].last_time=PAL_FRAMES(timer_sda);
        }
    }
    }
}
