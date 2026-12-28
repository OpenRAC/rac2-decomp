#include "common.h"
#include "enums/text_id_kr.h"
#include "enums/level.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/usage_stat.h"
#include "game/gameplay.h"
#include "globals/player_bolts.h"
#include "enums/skill_point.h"
#include "enums/hero_anim.h"

extern void msg_box_show_short_text_id_kr(int first, int second);
extern int subtitle_request_voice_line_kr(int key, int selection);
extern PlayerBolts g_player_bolts __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern int g_scene_trigger_flag_l00 MACRO_ADDR;
extern unsigned char g_skill_points_from_16[] __attribute__((sda));
extern unsigned int g_ship_parts_shown MACRO_ADDR;
extern UsageStat g_subtitle_history[];
extern UsageStat g_progress_statistics[];
extern unsigned short g_tutorial_stat_flag[];

extern unsigned char g_weapon_mods_owned[] __attribute__((sda));
extern unsigned char g_item_owned_flags[] __attribute__((sda));

extern unsigned int g_frame_counter MACRO_ADDR;
extern int g_level_frame_count_alt MACRO_ADDR;
/* Every frame, tracks player stats and unlocks. It counts quick left-right stick flicks, counts long airborne times, and checks a few conditions that award skill points. */
void hero_update_stat_trackers_kr(void)
{
    float stick[4], stick_magnitude;
    int is_negative,slot,item_count;
    Hero *hero_state;
    if((g_ship_parts_shown&0xbb50)==0xbb50 && !g_skill_points_from_16[SKILL_POINT_NICE_RIDE - 16]) {
        g_skill_points_from_16[SKILL_POINT_NICE_RIDE - 16]=1;
        (void)snd_play_from_global_bank(1,0,0);
        msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT,-1);
        g_scene_trigger_flag_l00=1;
    }
    if(!g_subtitle_history[33].count && g_current_map_index<5 && !g_progress_statistics[39].count && g_hero.state.current!=HERO_STATE_LOOK && g_hero.state.current!=HERO_STATE_LOOK_WITH_WEAPON) {
        qzero_nc(stick);
        stick[0]=g_pad_state.analog[0];
        stick[1]=g_pad_state.analog[1];
        stick_magnitude=math_fabs(stick[0]);
        is_negative=stick[0]<0.0f;
        hero_state=&g_hero;
        switch(hero_state->stick_sway_step) {
        case 0:
            if(stick_magnitude>0.8f) {
                hero_state->stick_sway_left=is_negative;
                hero_state->stick_sway_step=1;
                hero_state->stick_sway_hold_frames=0;
                hero_state->stick_sway_frames=0;
            }
            break;
        case 1:
            ++hero_state->stick_sway_hold_frames;
            if(stick_magnitude<0.2f) {
                if(hero_state->stick_sway_hold_frames>=11) { hero_state->stick_sway_frames=0; hero_state->stick_sway_step=2; } else
                hero_state->stick_sway_step=0;
            } else if(hero_state->stick_sway_left!=is_negative) {
                if(hero_state->stick_sway_hold_frames>=11) { hero_state->stick_sway_frames=0; hero_state->stick_sway_step=3; } else
                hero_state->stick_sway_step=0;
            }
            break;
        case 2:
            ++hero_state->stick_sway_frames;
            if(stick_magnitude>0.8f && is_negative!=hero_state->stick_sway_left) {
                hero_state->stick_sway_frames=0; hero_state->stick_sway_step=3;
                break;
            }
            if(g_hero.stick_sway_frames>120) g_hero.stick_sway_step=0;
            break;
        case 3:
            ++hero_state->stick_sway_frames;
            if(hero_state->stick_sway_frames>40 && hero_state->stick_sway_frames>hero_state->stick_sway_hold_frames+20) {
                if(g_progress_statistics[40].count<65535) ++g_progress_statistics[40].count;
                if(g_frame_counter>g_progress_statistics[40].last_time) g_progress_statistics[40].last_time=g_frame_counter;
                { unsigned int bit = 1 << g_current_map_index; g_progress_statistics[40].level_mask=(g_progress_statistics[40].level_mask|bit)|0x80000000; }
                if(g_progress_statistics[40].count>=2) subtitle_request_voice_line_kr(0x9ca,0x21);
                hero_state->stick_sway_step=0;
            } else if(stick_magnitude<0.2f || is_negative==g_hero.stick_sway_left) g_hero.stick_sway_step=0;
            break;
        }
    }
    if(g_level_frame_count_alt>0 && (g_level_frame_count_alt&127)==0) {
        if(!g_subtitle_history[61].count && !g_tutorial_stat_flag[0]) {
            unsigned char *map=g_item_slot_to_record;
            WeaponRow *entries=(WeaponRow *)&g_weapon_table_l00[0].is_weapon;
            item_count=0;
            for(slot=0;slot<56;slot++) {
                if(!entries[*(unsigned char *)(slot+(unsigned int)map)].slot && slot!=10 && g_item_owned_flags[slot]) item_count++;
            }
            if(item_count>=9) subtitle_request_voice_line_kr(0x9e6,0x3d);
        }
        if(g_hero.state.control_mode==HERO_MODE_SWIM && g_hero.control_mode_timer>300 && !g_hero.pack_disabled && !g_subtitle_history[122].count && !g_hero.dive_lockout && (int)g_hero.moby->pclass->seqs[HERO_ANIM_SWIM]) subtitle_request_voice_line_kr(0xa23,0x7a);
        if(((int *)&g_player_bolts)[2]==80 && !g_subtitle_history[137].count) {
            if(!g_skill_points_from_16[SKILL_POINT_NANO_TO_THE_MAX - 16]) {
                g_skill_points_from_16[SKILL_POINT_NANO_TO_THE_MAX - 16]=1;
                (void)snd_play_from_global_bank(1,0,0);
                msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT,-1);
                g_scene_trigger_flag_l00=1;
            }
            subtitle_request_voice_line_kr(0xa32,0x89);
        }
        if(!g_subtitle_history[88].count) {
            unsigned char *items=g_weapon_mods_owned;
            if(items[g_hero.items[0].item_id]&32) subtitle_request_voice_line_kr(0xa01,0x58);
        }
        if(g_current_map_index==LEVEL_FELTZIN_SYSTEM) g_subtitle_history[91].count=65535;
    }
    if(!g_hero.locked_on) g_hero.locked_on_frames=0;
    else if(g_hero.state.current) ++g_hero.locked_on_frames;
    if(g_hero.locked_on_frames>90) {
        if(g_progress_statistics[37].count<65535) ++g_progress_statistics[37].count;
        if(g_frame_counter>g_progress_statistics[37].last_time) g_progress_statistics[37].last_time=g_frame_counter;
        { unsigned int bit = 1 << g_current_map_index; g_progress_statistics[37].level_mask=(g_progress_statistics[37].level_mask|bit)|0x80000000; }
    }
    if(g_level_frame_count_alt<5 || (g_level_frame_count_alt&511)==21) menu_update_entry_states();
    level_advance_checked_cursor();
}
