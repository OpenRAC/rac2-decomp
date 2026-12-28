#include "common.h"
#include "enums/item_id.h"
#include "moby_classes.h"
#include "pal_frames.h"
#include "structs/checkpoint.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/usage_stat.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern CheckpointState g_level_checkpoint_l06;
/* skill_point_zone_update_pal, the PAL copy of skill_point_zone_update: the same C, where the frame counter is
   scaled to 50 Hz at each use and the limits become 900, 200 and 270000. */
#include "pvars/skill_point_zone.h"

typedef struct { char pad[0x70]; unsigned int timestamp; } L06Session;

extern char g_subtitle_state_l06[];
extern UsageStat g_progress_statistics[];
extern unsigned char g_moby_kill_counts[][0x400];

extern UsageStat g_subtitle_history[];

extern unsigned char g_has_thermanator;
extern unsigned int g_frame_counter;
extern int g_current_map_index;
extern char *g_moby_list_head_l06;
extern int g_skill_point_zone_entered __attribute__((sda));
extern int subtitle_request_voice_line_pal(int, int);
static __inline__ unsigned int L06StatLevelMask(unsigned int flags, int level)
{
    return flags & (1 << level);
}

extern unsigned int L06FrameSda SDATA(D_001A7390);
extern int L06LevelSda SDATA(D_001A79F0);

/* Watches the hero inside the Notak trigger zones and awards the matching skill point or stat when its conditions are met (PAL: 50 Hz timings). */
void skill_point_zone_update_pal(Moby *obj)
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
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_00) && !*(int *)g_subtitle_state_l06 && *(int *)(g_subtitle_state_l06 + 0x24)==-1 && !g_has_thermanator) {
            if (PAL_FRAMES(g_frame_counter)-g_subtitle_history[54].last_time>900 || !g_subtitle_history[54].last_time) subtitle_request_voice_line_pal(0x9df,0x36);
            else if (g_subtitle_history[54].last_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[54].last_time=PAL_FRAMES(g_frame_counter);
        }
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_00)) {
            slot_index=(unsigned short)obj->uid;
            if (!g_level_checkpoint_l06.mobys.gone[(short)slot_index]) {
                slot_bits=g_moby_kill_counts[g_current_map_index][(short)slot_index>>1];
                if (!((slot_index&1) ? (slot_bits>>4)&7 : slot_bits&7)) {
                    if(g_hero.item_anim_item_id==ITEM_THERMANATOR) {
                        unsigned short slot;
                        vars->has_spoken=1;
                        slot=(unsigned short)obj->uid;
                        if(slot&1) {
                            if(((g_moby_kill_counts[L06LevelSda][(short)slot>>1]>>4)&7)!=7) g_moby_kill_counts[L06LevelSda][(short)slot>>1]+=16;
                        } else {
                            if((g_moby_kill_counts[L06LevelSda][(short)slot>>1]&7)!=7) g_moby_kill_counts[L06LevelSda][(short)slot>>1]+=1;
                        }
                    }
                    if(!*(int *)g_subtitle_state_l06 && *(int *)(g_subtitle_state_l06 + 0x24)==-1 && !vars->has_spoken) {
                        if(g_subtitle_history[55].count) {
                            if(PAL_FRAMES(g_frame_counter)-g_subtitle_history[55].last_time>900 || !g_subtitle_history[55].last_time) subtitle_request_voice_line_pal(0x9e0,0x37);
                            else if(g_subtitle_history[55].last_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[55].last_time=PAL_FRAMES(g_frame_counter);
                        } else {
                            now=L06FrameSda;
                            g_subtitle_history[55].count++;
                            if(g_subtitle_history[55].last_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[55].last_time=PAL_FRAMES(g_frame_counter);
                            g_subtitle_history[55].level_mask|=(1<<g_current_map_index);
                            g_subtitle_history[55].level_mask|=0x80000000;
                        }
                    }
                }
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_08)) {
            if(g_hero.state.current==HERO_STATE_CRANK) vars->hero_cranked=1;
            if(vars->hero_cranked && g_hero.state.current!=HERO_STATE_CRANK) {
                for(other=g_moby_list_head_l06;other;other=other->next) {
                    if(other->oclass==MOBY_CLASS_BOLT_CRANK_2 && fast_vec_dist(other->position,g_hero.motion.pos)<3.0f && *(float *)other->pvars!=1.0f && vars->hero_cranked) {
                        vars->hero_cranked=0;
                        vars->line_kind++;
                        if(vars->line_kind==3 || vars->line_kind==6) subtitle_request_voice_line_pal(0x9e2,0x39);
                    }
                }
            }
        }
        if(g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !*(int *)g_subtitle_state_l06 && *(int *)(g_subtitle_state_l06 + 0x24)==-1 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_04)) {
            vars->frames_inside++;
            if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_04) && vars->frames_inside>200 && !g_subtitle_history[50].count) subtitle_request_voice_line_pal(0x9db,0x32);
        } else {
            if(g_hero.state.control_mode==HERO_MODE_SWIM) g_subtitle_history[50].count=65535;
            else vars->frames_inside=0;
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_18)) g_skill_point_zone_entered=1;
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_1C) && !*(int *)g_subtitle_state_l06 && *(int *)(g_subtitle_state_l06 + 0x24)==-1 && g_skill_point_zone_entered) {
            if(g_subtitle_history[56].count) subtitle_request_voice_line_pal(0x9e1,0x38);
            else {
                now=g_frame_counter;
                g_subtitle_history[56].count++;
                if(g_subtitle_history[56].last_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[56].last_time=PAL_FRAMES(g_frame_counter);
                g_subtitle_history[56].level_mask|=(1<<g_current_map_index);
                g_subtitle_history[56].level_mask|=0x80000000;
            }
        }
        if(PAL_FRAMES(g_frame_counter)-((L06Session *)g_progress_statistics)->timestamp>270000 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_34) && !L06StatLevelMask(g_subtitle_history[12].level_mask, g_current_map_index)) subtitle_request_voice_line_pal(0x9b5,0xc);
        break;
    }
}
