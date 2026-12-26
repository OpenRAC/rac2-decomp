#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
extern int g_player_bolts[] __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern int g_collection_progress_flag MACRO_ADDR;
extern unsigned char g_hero_event_flags[] __attribute__((sda));
extern unsigned int g_equipment_bits MACRO_ADDR;
typedef struct {
 char pad0[0x18c];
 unsigned short f18c;
 char pad18e[0x14e];
 unsigned short f2dc;
 char pad2de[0x142];
 unsigned short f420;
 char pad422[0x22];
 unsigned short f444;
 char pad446[0x172];
 unsigned short f5b8;
 char pad5ba[0xb2];
 unsigned short f66c;
} State_flags;
extern State_flags g_subtitle_history;
typedef struct {
 char pad0[0xfc]; unsigned short ffc; char padfe[0xbe];
 unsigned short f1bc;
 char pad1be[0x2];
 unsigned int f1c0;
 unsigned int f1c4;
 char pad1c8[0xc];
 unsigned short f1d4;
 char pad1d6[0xa];
 unsigned short f1e0;
 char pad1e2[0x2];
 unsigned int f1e4;
 unsigned int f1e8;
} State_stats;
extern State_stats g_progress_statistics;
extern unsigned short g_tutorial_stat_flag[];

extern unsigned char g_movie_seen_flags[] __attribute__((sda));
extern unsigned char g_item_owned_flags[] __attribute__((sda));


extern unsigned int g_frame_counter MACRO_ADDR;
extern int g_hero_tick_counter MACRO_ADDR;
extern PadState g_pad_state;
extern u8 g_item_slot_to_record[];
typedef struct { char pad[12]; int kind; char rest[0xd0]; } CountedEntry;
extern WeaponRow g_weapon_l00_table[];
extern int snd_play_from_global_bank(int,int,void *);
extern void value_set_entry_by_index(int,int);
extern float math_fabs(float);
extern int subtitle_request_voice_line(int,int);
extern int menu_update_entry_states(void);
extern void level_advance_checked_cursor(void);
/* Every frame, tracks player stats and unlocks. It counts quick left-right stick flicks, counts long airborne times, and checks a few conditions that award skill points. */
void hero_update_stat_trackers(void)
{
    float stick[4], stick_magnitude;
    int is_negative,slot,item_count;
    Hero *hero_state;
    if((g_equipment_bits&0xbb50)==0xbb50 && !g_hero_event_flags[0xD]) {
        g_hero_event_flags[0xD]=1;
        (void)snd_play_from_global_bank(1,0,0);
        value_set_entry_by_index(0x1233,-1);
        g_collection_progress_flag=1;
    }
    if(!g_subtitle_history.f18c && g_current_map_index<5 && !g_progress_statistics.f1d4 && g_hero.state.current!=HERO_STATE_LOOK && g_hero.state.current!=HERO_STATE_LOOK_WITH_WEAPON) {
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
                if(g_progress_statistics.f1e0<65535) ++g_progress_statistics.f1e0;
                if(g_frame_counter>g_progress_statistics.f1e4) g_progress_statistics.f1e4=g_frame_counter;
                { unsigned int bit = 1u << g_current_map_index; g_progress_statistics.f1e8=(g_progress_statistics.f1e8|bit)|0x80000000u; }
                if(g_progress_statistics.f1e0>=2) subtitle_request_voice_line(0x9ca,0x21);
                hero_state->stick_sway_step=0;
            } else if(stick_magnitude<0.2f || is_negative==g_hero.stick_sway_left) g_hero.stick_sway_step=0;
            break;
        }
    }
    if(g_hero_tick_counter>0 && (g_hero_tick_counter&127)==0) {
        if(!g_subtitle_history.f2dc && !g_tutorial_stat_flag[0]) {
            unsigned char *map=g_item_slot_to_record;
            CountedEntry *entries=(CountedEntry *)&g_weapon_l00_table[0].is_weapon;
            item_count=0;
            for(slot=0;slot<56;slot++) {
                if(!entries[*(unsigned char *)(slot+(unsigned int)map)].kind && slot!=10 && g_item_owned_flags[slot]) item_count++;
            }
            if(item_count>=9) subtitle_request_voice_line(0x9e6,0x3d);
        }
        if(g_hero.state.control_mode==HERO_MODE_SWIM && g_hero.control_mode_timer>300 && !g_hero.pack_disabled && !g_subtitle_history.f5b8 && !g_hero.dive_lockout && *(int *)(((char *)g_hero.moby->pclass)+0x134)) subtitle_request_voice_line(0xa23,0x7a);
        if(g_player_bolts[2]==80 && !g_subtitle_history.f66c) {
            if(!g_hero_event_flags[7]) {
                g_hero_event_flags[7]=1;
                (void)snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index(0x1233,-1);
                g_collection_progress_flag=1;
            }
            subtitle_request_voice_line(0xa32,0x89);
        }
        if(!g_subtitle_history.f420) {
            Hero *hero = &g_hero;
            unsigned char *items=g_movie_seen_flags;
            if(items[hero->items[0].item_id]&32) subtitle_request_voice_line(0xa01,0x58);
        }
        if(g_current_map_index==5) g_subtitle_history.f444=65535;
    }
    if(!g_hero.locked_on) g_hero.locked_on_frames=0;
    else if(g_hero.state.current) ++g_hero.locked_on_frames;
    if(g_hero.locked_on_frames>90) {
        if(g_progress_statistics.f1bc<65535) ++g_progress_statistics.f1bc;
        if(g_frame_counter>g_progress_statistics.f1c0) g_progress_statistics.f1c0=g_frame_counter;
        { unsigned int bit = 1u << g_current_map_index; g_progress_statistics.f1c4=(g_progress_statistics.f1c4|bit)|0x80000000u; }
    }
    if(g_hero_tick_counter<5 || (g_hero_tick_counter&511)==21) menu_update_entry_states();
    level_advance_checked_cursor();
}
