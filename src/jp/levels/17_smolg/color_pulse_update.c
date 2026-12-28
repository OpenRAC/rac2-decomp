#include "common.h"
#include "enums/text_id_kr.h"
#include "kill_counts.h"
#include "enums/progress_flag.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "pvars/snapper.h"
#include "pvars/fan.h"
#include "pvars/grulch.h"
#include "pvars/proximity_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/collision.h"
#include "globals/entity_base_gp.h"
#include "structs/vector.h"

extern void msg_box_show_short_text_id_jp(int first, int second);
extern int subtitle_request_voice_line_jp(int key, int selection);

extern CheckpointState g_level_checkpoint_l17;

extern unsigned char g_moby_kill_counts[], g_grulch_reachable_flag, g_game_flag_table[];
extern int g_current_map_index SDATA(D_001A79F0);
extern EntityBaseGp *entity_base_ptr __asm__("D_L17_001B2C1C") __attribute__((sda));
extern EntityBaseGp *entity_base_gp SDATA(D_L17_001B2C1C);
extern void *part_spawn_ground_effect(void *, int, float, float, unsigned, int, int, void *, float, int);
/* Spins and sparkles an uncollected pickup; when the player comes within 1.5 units it bumps the
   pickup's saved count and triggers its linked entity, and when inactive it removes itself once
   that entity dies. */
void UpdateProximityPickup_jp(Moby *moby)
{
    ProximityPickupVars *vars=moby->pvars;
    unsigned short id;
    unsigned char *position;
    int pass,sign,count;
    int bits;
    float size,ang,speed,scale;
    float vel[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    if (moby->state == 0) {
        id=(u16)moby->uid;
        if(g_level_checkpoint_l17.mobys.gone[(short)id]!=0) goto remove_self;
        {
            bits=KILL_COUNT_BYTE(id);
            if(id&1) bits=(bits>>4)&7; else bits=bits&7;
            if (!bits) {
                position=moby->position;
                {
                    moby->rot[2]=FastAddRotations(moby->rot[2],DEG(5));
                    pass=1;
                    do {
                        size=math_random_float_range(2.0f,5.0f);
                        sign=math_random_int_below(2); if(sign==0)--sign;
                        ang=math_random_angle();
                        speed=math_random_float_range(DEG(20),DEG(88));
                        scale=math_random_float_range(0.05f,0.1f);
                        vec_build_spherical_offset(vel,scale,ang,speed);
                        qcopy(pos,position);
                        pos[0]+=math_random_signed_float_range(0.0f,0.15f);
                        pos[1]+=math_random_signed_float_range(0.0f,0.15f);
                        pos[2]+=math_random_signed_float_range(0.0f,0.15f);
                        part_spawn_ground_effect(pos, 3, size*0.1f, size, 0x208020ff, 0, sign, vel, 0.006f, 0);
                        part_spawn_ground_effect(pos, 3, size*0.03f, size*0.3f, 0x20ffffff, 1, -sign, vel, 0.006f, 0);
                    } while(--pass>=0);
                    if(vec_distance_xy(position,g_hero.motion.pos)<1.5f) {
                        unsigned short pickupId;
                        unsigned char *counter;
                        g_grulch_reachable_flag=1;
                        pickupId=(u16)moby->uid;
                        if(pickupId&1) {
                            counter=(((short)pickupId>>1)+(g_current_map_index<<10))+g_moby_kill_counts;
                            if(((*counter>>4)&7)!=7)*counter+=16;
                        } else {
                            counter=(((short)pickupId>>1)+(g_current_map_index<<10))+g_moby_kill_counts;
                            if((*counter&7)!=7)++*counter;
                        }
                        if(vars->target_index!=-1) {
                            ((unsigned short *)moby)[0x1a]|=1;
                            moby->in_view=0;
                            moby_switch(&entity_base_ptr[vars->target_index],1);
                            moby_set_state(moby,1,-1);
                        } else goto remove_self;
                    }
                    return;
                }
            }
        }
remove_self:
        DeleteMoby(moby);
        return;
    }
    if(vars->target_index!=-1) {
        int state;
        state=entity_base_gp[vars->target_index].state;
        if (state != 0xfe) {
            if(state!=0xfd)return;
        }
    }
    {
        msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_HYPNOMATIC_PART,0x78);
        count=g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN]?1:2;
        if(g_game_flag_table[PROGRESS_MOONSTONES_TRADED])--count;
        if(count>0)subtitle_request_voice_line_jp(0xa0f,0x66);else subtitle_request_voice_line_jp(0xa10,0x67);
        DeleteMoby(moby);
    }
}
