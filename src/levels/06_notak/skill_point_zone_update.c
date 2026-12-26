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
extern unsigned int g_frame_counter;
extern int g_current_map_index;
extern char *g_moby_l06_list_head;
extern int g_skill_point_zone_entered __attribute__((sda));
extern unsigned int L06FrameSda SDATA(D_001A7390);
extern int L06LevelSda SDATA(D_001A79F0);
extern int IsPointInCuboid(char *, int);
extern int subtitle_request_voice_line(int, int);
extern float fast_vec_dist(void *, void *);
/* Returns the bit for the given level out of a per-level bit mask: nonzero if it is set. */
static __inline__ unsigned int L06StatLevelMask(unsigned int flags, int level)
{
    return flags & (1U << level);
}

/* Watches the hero inside the Notak trigger zones and awards the matching skill point or stat when its conditions are met. */
void skill_point_zone_update(Moby *obj)
{
    SkillPointZoneVars *vars = obj->pvars;
    Moby *other;
    unsigned short slot_index;
    int slot_bits;
    unsigned int now;
    switch (obj->state) {
    case 0:
        obj->update_dist=255; obj->state=1;
        vars->line_kind=0; vars->hero_cranked=0;
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion,vars->cuboid_index_00) && !*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && !g_skill_point_zone_flag) {
            now=g_frame_counter;
            if (now-g_subtitle_history[54].timestamp>1080 || !g_subtitle_history[54].timestamp) subtitle_request_voice_line(0x9df,0x36);
            else if (g_subtitle_history[54].timestamp<now) g_subtitle_history[54].timestamp=now;
        }
        if (IsPointInCuboid(&g_hero.motion,vars->cuboid_index_00)) {
            slot_index=(unsigned short)obj->uid;
            if (!((L06TriggerFlags *)g_level_collected_flags)->flag[(short)slot_index]) {
                slot_bits=g_moby_nibble_table[g_current_map_index][(short)slot_index>>1];
                if (!((slot_index&1) ? (slot_bits>>4)&7 : slot_bits&7)) {
                    if(g_hero.item_anim_item_id==0x27) {
                        unsigned short slot;
                        vars->has_spoken=1;
                        slot=(unsigned short)obj->uid;
                        if(slot&1) {
                            if(((g_moby_nibble_table[L06LevelSda][(short)slot>>1]>>4)&7)!=7) g_moby_nibble_table[L06LevelSda][(short)slot>>1]+=16;
                        } else {
                            if((g_moby_nibble_table[L06LevelSda][(short)slot>>1]&7)!=7) g_moby_nibble_table[L06LevelSda][(short)slot>>1]+=1;
                        }
                    }
                    if(!*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && !vars->has_spoken) {
                        if(g_subtitle_history[55].count) {
                            now=L06FrameSda;
                            if(now-g_subtitle_history[55].timestamp>1080 || !g_subtitle_history[55].timestamp) subtitle_request_voice_line(0x9e0,0x37);
                            else if(g_subtitle_history[55].timestamp<now) g_subtitle_history[55].timestamp=now;
                        } else {
                            now=L06FrameSda;
                            g_subtitle_history[55].count++;
                            if(g_subtitle_history[55].timestamp<now) g_subtitle_history[55].timestamp=now;
                            g_subtitle_history[55].levels|=(1<<g_current_map_index);
                            g_subtitle_history[55].levels|=0x80000000u;
                        }
                    }
                }
            }
        }
        if(IsPointInCuboid(&g_hero.motion,vars->cuboid_index_08)) {
            if(g_hero.state.current==HERO_STATE_CRANK) vars->hero_cranked=1;
            if(vars->hero_cranked && g_hero.state.current!=HERO_STATE_CRANK) {
                for(other=g_moby_l06_list_head;other;other=other->next) {
                    if(other->oclass==0xb57 /* moby class 2903 */ && fast_vec_dist(other->position,g_hero.motion.pos)<3.0f && *(float *)(other->pvars + 0)!=1.0f && vars->hero_cranked) {
                        vars->hero_cranked=0;
                        (vars->line_kind)++;
                        if(vars->line_kind==3 || vars->line_kind==6) subtitle_request_voice_line(0x9e2,0x39);
                    }
                }
            }
        }
        if(g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_04)) {
            (vars->frames_inside)++;
            if(IsPointInCuboid(&g_hero.motion,vars->cuboid_index_04) && vars->frames_inside>240 && !g_subtitle_history[50].count) subtitle_request_voice_line(0x9db,0x32);
        } else {
            if(g_hero.state.control_mode==HERO_MODE_SWIM) g_subtitle_history[50].count=65535;
            else vars->frames_inside=0;
        }
        if(IsPointInCuboid(&g_hero.motion,vars->cuboid_index_18)) g_skill_point_zone_entered=1;
        if(IsPointInCuboid(&g_hero.motion,vars->cuboid_index_1C) && !*(int *)(g_skill_point_state + 0) && *(int *)(g_skill_point_state + 0x24)==-1 && g_skill_point_zone_entered) {
            if(g_subtitle_history[56].count) subtitle_request_voice_line(0x9e1,0x38);
            else {
                now=g_frame_counter;
                g_subtitle_history[56].count++;
                if(g_subtitle_history[56].timestamp<now) g_subtitle_history[56].timestamp=now;
                g_subtitle_history[56].levels|=(1<<g_current_map_index);
                g_subtitle_history[56].levels|=0x80000000u;
            }
        }
        if(g_frame_counter-((L06Session *)g_progress_statistics)->timestamp>324000 && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_34) && !L06StatLevelMask(g_subtitle_history[12].levels, g_current_map_index)) subtitle_request_voice_line(0x9b5,0xc);
        break;
    }
}
