#include "names.h"
/* func_PAL_L06_004351A8, the PAL copy of func_L06_00430C60: the same C, where the frame counter is
   scaled to 50 Hz at each use and the limits become 900, 200 and 270000. */
#include "common.h"
#include "pvars/skill_point_zone.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char g_skill_point_state[], g_level_collected_flags[], g_progress_statistics[];
extern unsigned char g_moby_nibble_table[][0x400];
typedef struct { char pad[0x70]; unsigned int timestamp; } L06Session;

typedef struct { char padding[0x464]; unsigned char flag[0]; } L06TriggerFlags;

typedef struct {
    unsigned short count;
    unsigned short unknown;
    unsigned int timestamp;
    unsigned int levels;
} L06StatRow;
extern L06StatRow g_subtitle_history[];

extern unsigned char g_skill_point_zone_flag;
extern unsigned int g_frame_counter MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern char *g_moby_l06_list_head;
extern int g_skill_point_zone_entered __attribute__((sda));
extern int IsPointInCuboid(char *, int);
extern int subtitle_request_voice_line_pal(int, int);
extern float fast_vec_dist(void *, void *);
static __inline__ unsigned int L06StatLevelMask(unsigned int flags, int level)
{
    return flags & (1U << level);
}

/* Watches the hero inside the Notak trigger zones and awards the matching skill point or stat when its conditions are met (PAL: 50 Hz timings). */
void skill_point_zone_update_pal(Moby *obj)
{
    SkillPointZoneVars *state = obj->pvars;
    Moby *p;
    unsigned short idx;
    int value;
    switch (obj->state) {
    case 0:
        obj->update_dist=255; obj->state=1;
        state->line_kind=0; state->hero_cranked=0;
        break;
    case 1:
        if (IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_00) && !*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && !g_skill_point_zone_flag) {
            if (((s32)g_frame_counter * 5 + 2) / 6-g_subtitle_history[54].timestamp>900 || !g_subtitle_history[54].timestamp) subtitle_request_voice_line_pal(0x9df,0x36);
            else if (g_subtitle_history[54].timestamp<((s32)g_frame_counter * 5 + 2) / 6) g_subtitle_history[54].timestamp=((s32)g_frame_counter * 5 + 2) / 6;
        }
        if (IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_00)) {
            idx=(unsigned short)obj->uid;
            if (!((L06TriggerFlags *)g_level_collected_flags)->flag[(short)idx]) {
                value=g_moby_nibble_table[g_current_map_index][(short)idx>>1];
                if (!((idx&1) ? (value>>4)&7 : value&7)) {
                    if(g_hero.item_anim_item_id==0x27) {
                        unsigned short slot;
                        state->has_spoken=1;
                        slot=(unsigned short)obj->uid;
                        if(slot&1) {
                            if(((g_moby_nibble_table[g_current_map_index][(short)slot>>1]>>4)&7)!=7) g_moby_nibble_table[g_current_map_index][(short)slot>>1]+=16;
                        } else {
                            if((g_moby_nibble_table[g_current_map_index][(short)slot>>1]&7)!=7) g_moby_nibble_table[g_current_map_index][(short)slot>>1]+=1;
                        }
                    }
                    if(!*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && !state->has_spoken) {
                        if(g_subtitle_history[55].count) {
                            if(((s32)g_frame_counter * 5 + 2) / 6-g_subtitle_history[55].timestamp>900 || !g_subtitle_history[55].timestamp) subtitle_request_voice_line_pal(0x9e0,0x37);
                            else if(g_subtitle_history[55].timestamp<((s32)g_frame_counter * 5 + 2) / 6) g_subtitle_history[55].timestamp=((s32)g_frame_counter * 5 + 2) / 6;
                        } else {
                            g_subtitle_history[55].count++;
                            if(g_subtitle_history[55].timestamp<((s32)g_frame_counter * 5 + 2) / 6) g_subtitle_history[55].timestamp=((s32)g_frame_counter * 5 + 2) / 6;
                            g_subtitle_history[55].levels|=(1<<g_current_map_index);
                            g_subtitle_history[55].levels|=0x80000000u;
                        }
                    }
                }
            }
        }
        if(IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_08)) {
            if(g_hero.state.current==HERO_STATE_CRANK) state->hero_cranked=1;
            if(state->hero_cranked && g_hero.state.current!=HERO_STATE_CRANK) {
                for(p=g_moby_l06_list_head;p;p=p->next) {
                    if(p->oclass==0xb57 && fast_vec_dist(p->position,(char *)(&g_hero.motion))<3.0f && *(float *)(p->pvars + 0)!=1.0f && state->hero_cranked) {
                        state->hero_cranked=0;
                        (state->line_kind)++;
                        if(state->line_kind==3 || state->line_kind==6) subtitle_request_voice_line_pal(0x9e2,0x39);
                    }
                }
            }
        }
        if(g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_04)) {
            (state->frames_inside)++;
            if(IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_04) && state->frames_inside>200 && !g_subtitle_history[50].count) subtitle_request_voice_line_pal(0x9db,0x32);
        } else {
            if(g_hero.state.control_mode==HERO_MODE_SWIM) g_subtitle_history[50].count=65535;
            else state->frames_inside=0;
        }
        if(IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_18)) g_skill_point_zone_entered=1;
        if(IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_1C) && !*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && g_skill_point_zone_entered) {
            if(g_subtitle_history[56].count) subtitle_request_voice_line_pal(0x9e1,0x38);
            else {
                g_subtitle_history[56].count++;
                if(g_subtitle_history[56].timestamp<((s32)g_frame_counter * 5 + 2) / 6) g_subtitle_history[56].timestamp=((s32)g_frame_counter * 5 + 2) / 6;
                g_subtitle_history[56].levels|=(1<<g_current_map_index);
                g_subtitle_history[56].levels|=0x80000000u;
            }
        }
        if(((s32)g_frame_counter * 5 + 2) / 6-((L06Session *)g_progress_statistics)->timestamp>270000 && IsPointInCuboid((char *)(&g_hero.motion),state->cuboid_index_34) && !L06StatLevelMask(g_subtitle_history[12].levels, g_current_map_index)) subtitle_request_voice_line_pal(0x9b5,0xc);
        break;
    }
}
