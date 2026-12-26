#include "common.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/moby.h"

extern CheckpointState g_level_l06_checkpoint;

#include "structs/hero.h"
extern int g_current_map_index;
extern u8 g_inventory_have_flags;
extern u8 g_moby_nibble_table[];
extern u8 g_moby_group_flags[];
extern int currentLevelGp SDATA(D_001A79F0);
extern int g_route_state_value __attribute__((sda));
extern int g_route_l06_flag __attribute__((sda));
extern float g_path_wait_seconds __attribute__((sda));
extern float g_path_pitch_rate __attribute__((sda));
extern float g_path_roll_rate __attribute__((sda));
extern char *g_path_list[];
extern int taxi_is_flying(void *);
extern void table_set_entry_field(void *, int);
extern float MobySpringTurn(void *, void *, float, float, float, float);
extern int moby_move_along_path_pal(void *, int, void *);
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern void hud_show_event_notice_pal(void *, int);
extern int hero_is_on_moby(void *);
extern void path_update_attached_point_table(void *);
extern void moby_turn_parts_toward_targets_pal(void *);
#define I(p,o) (*(int *)((p)+(o)))
#define F(p,o) (*(float *)((p)+(o)))
#define H(p,o) (*(u16 *)((p)+(o)))
#define B(p,o) (*(u8 *)((p)+(o)))
typedef struct {
    char pad[0x60];
    float timer;
    int moving;
    int unknown_68;
    float pitch_rate;
    float roll_rate;
    int forced_route;
    int point_index;
    int enabled;
    int trigger[5], approach[5], depart[5], back[5];
    char padD0[0x2C];
    float yaw_rate;
    int persistent;
    int return_timer;
    float base_height;
} Routes;
#define M ((Moby *)moby)

/* Updates the Taxi moby (class 816). It waits at a stop, flies along a path to the next stop when called, and flies back when it is done (PAL: 50 Hz timings). */
void UpdateRouteMoby_pal(char *moby)
{
    float old_pos[4] __attribute__((aligned(16)));
    float old_rot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    Routes *vars = *(Routes **)(moby+0x68);
    char *node;
    if (g_current_map_index == LEVEL_JOBA) {
      if (!vars->persistent && g_inventory_have_flags) {
        DeleteMoby(moby);
        return;
      }
    }
    table_set_entry_field(moby,taxi_is_flying(moby));
    if (g_route_l06_flag) {
        int i;
        for(i=0;i<I(g_path_list[vars->approach[0]],0);i++)
            effect_create_timed(g_path_list[vars->approach[0]]+16+i*16,moby,4,0x800000FF,127,2,255,0.333f);
        for(i=0;i<I(g_path_list[vars->depart[0]],0);i++)
            effect_create_timed(g_path_list[vars->depart[0]]+16+i*16,moby,4,0x8000FF00,127,2,255,0.333f);
        for(i=0;i<I(g_path_list[vars->back[0]],0);i++)
            effect_create_timed(g_path_list[vars->back[0]]+16+i*16,moby,4,0x80FF0000,127,2,255,0.333f);
    }
    qcopy(old_pos,moby+0x10);
    qcopy(old_rot,moby+0xF0);
    switch(M->state) {
    case 0:
        vars->base_height=F(moby,0x18);
        if(vars->approach[0]!=-1) {
            rot[2]=fast_arc_tan(F(g_path_list[vars->approach[0]],0x20)-F(moby,0x10),F(g_path_list[vars->approach[0]],0x24)-F(moby,0x14));
            if ((H(moby,0x34)^1)&1) {
                node=g_path_list[vars->approach[0]];
                qcopy(moby+0x10,node+0x10);
                qcopy(moby+0xF0,rot);
                vars->base_height=F(node,0x18);
            } else {
                moby_fuse_linked_objects(moby,g_path_list[vars->approach[0]]+16,rot,0,0);
                vars->base_height=F(g_path_list[vars->approach[0]],0x18);
            }
        } else if(vars->depart[0]!=-1) {
            rot[2]=fast_arc_tan(F(g_path_list[vars->depart[0]],0x20)-F(moby,0x10),F(g_path_list[vars->depart[0]],0x24)-F(moby,0x14));
            if ((H(moby,0x34)^1)&1) {
                node=g_path_list[vars->depart[0]];
                qcopy(moby+0x10,node+0x10);
                qcopy(moby+0xF0,rot);
                vars->base_height=F(node,0x18);
            } else {
                moby_fuse_linked_objects(moby,g_path_list[vars->depart[0]]+16,rot,0,0);
                vars->base_height=F(g_path_list[vars->depart[0]],0x18);
            }
        }
        M->draw_dist=0x80; B(moby,0x30)=255; vars->forced_route=-1;
        M->state=1; I(moby,0x98)=0;
        {
            u16 id=H(moby,0xB2);
            if (!g_level_l06_checkpoint.mobys.gone[(s16)id]) {
                int bits=g_moby_nibble_table[((s16)id>>1)+(currentLevelGp<<10)];
                if (!((id & 1) ? ((bits >> 4) & 7) != 0 : (bits & 7) != 0)) break;
            }
            DeleteMoby(moby); return;
        }
    case 1: {
        int i;
        if (!vars->enabled) break;
        if (!(g_moby_group_flags[B(moby,0xB0)+(currentLevelGp<<4)]&0x80)) break;
        for(i=0;i<5;i++) {
            if(vars->trigger[i]==-1 && vars->forced_route!=i) continue;
            if(!IsPointInCuboid(g_hero.motion.pos,vars->trigger[i]) && vars->forced_route!=i) continue;
            I(moby,0x98)=I(*(char **)(moby+0x24),0x10);
            if(vars->approach[i]!=-1) {
                rot[2]=fast_arc_tan(F(g_path_list[vars->approach[i]],0x20)-F(moby,0x10),F(g_path_list[vars->approach[i]],0x24)-F(moby,0x14));
                moby_fuse_linked_objects(moby,g_path_list[vars->approach[i]]+16,rot,0,0);
                vars->base_height=F(g_path_list[vars->approach[i]],0x18);
            } else if (vars->depart[i]!=-1) {
                if(fast_vec_dist(moby+0x10,g_path_list[vars->depart[i]]+16)>4) {
                    rot[2]=fast_arc_tan(F(g_path_list[vars->depart[i]],0x20)-F(moby,0x10),F(g_path_list[vars->depart[i]],0x24)-F(moby,0x14));
                    moby_fuse_linked_objects(moby,g_path_list[vars->depart[i]]+16,rot,0,0);
                    vars->base_height=F(g_path_list[vars->depart[i]],0x18);
                }
                MobySpringTurn(moby,&vars->yaw_rate,fast_arc_tan(F(g_path_list[vars->depart[i]],0x20)-F(moby,0x10),F(g_path_list[vars->depart[i]],0x24)-F(moby,0x14)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
            }
            M->command=i; M->state=2; M->draw_dist=0x80;
            vars->timer=g_path_wait_seconds*(0.020000001f); vars->moving=1; vars->forced_route=-1;
            break;
        }
        break;
    }
    case 2:
        if(vars->approach[M->command]==-1 || moby_move_along_path_pal(moby,vars->approach[M->command],&vars->point_index)) {
            M->state=3; I((char *)vars,0xE4)=-1;
        }
        break;
    case 3: {
        int i;
        MobySpringTurn(moby,&vars->yaw_rate,fast_arc_tan(F(g_path_list[vars->depart[M->command]],0x20)-F(moby,0x10),F(g_path_list[vars->depart[M->command]],0x24)-F(moby,0x14)),PAL_ACCEL(DEG_PER_SEC(2)),PAL_ACCEL(DEG_PER_SEC(2)),0.024434613f);
        math_approach_target_with_direction_mode(moby+0xF4,0,&vars->pitch_rate,g_path_pitch_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_path_pitch_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),PAL_SPEED(PER_SEC(DEG(720))),0);
        math_approach_target_with_direction_mode(moby+0xF0,0,&vars->roll_rate,g_path_roll_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_path_roll_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),PAL_SPEED(PER_SEC(DEG(720))),0);
        if(g_hero.ground_moby==moby && !g_hero.air_frames) {
            hud_show_event_notice_pal(moby,M->command);
            if((g_pad_state.pressed&PAD_TRIANGLE) && g_route_state_value==8) {
                vars->timer=0; M->state=5; vars->moving=1;
            }
        }
        for(i=0;i<5;i++) {
            if(vars->trigger[i]==-1 && vars->forced_route!=i) continue;
            if(i==M->command) continue;
            if(!IsPointInCuboid(g_hero.motion.pos,vars->trigger[i]) && vars->forced_route!=i) continue;
            I(moby,0x98)=I(*(char **)(moby+0x24),0x10);
            if(vars->approach[i]!=-1) {
                rot[2]=fast_arc_tan(F(g_path_list[vars->approach[i]],0x20)-F(moby,0x10),F(g_path_list[vars->approach[i]],0x24)-F(moby,0x14));
                moby_fuse_linked_objects(moby,g_path_list[vars->approach[i]]+16,rot,0,0);
                vars->base_height=F(g_path_list[vars->approach[i]],0x18);
            } else if (vars->depart[i]!=-1) {
                if(fast_vec_dist(moby+0x10,g_path_list[vars->depart[i]]+16)>4) {
                    rot[2]=fast_arc_tan(F(g_path_list[vars->depart[i]],0x20)-F(moby,0x10),F(g_path_list[vars->depart[i]],0x24)-F(moby,0x14));
                    moby_fuse_linked_objects(moby,g_path_list[vars->depart[i]]+16,rot,0,0);
                    vars->base_height=F(g_path_list[vars->depart[i]],0x18);
                }
                MobySpringTurn(moby,&vars->yaw_rate,fast_arc_tan(F(g_path_list[vars->depart[i]],0x20)-F(moby,0x10),F(g_path_list[vars->depart[i]],0x24)-F(moby,0x14)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
            }
            M->command=i; M->state=2; M->draw_dist=0x80;
            vars->timer=g_path_wait_seconds*(0.020000001f); vars->moving=1; vars->forced_route=-1;
            break;
        }
        break;
    }
    case 4: M->state=5; break;
    case 5:
        if(hero_is_on_moby(moby)) {
            g_hero.jump_lock_timer=4; g_hero.carried_timer=8;
            path_update_attached_point_table(moby);
        }
        if(moby_move_along_path_pal(moby,vars->depart[M->command],&vars->point_index)) {
            M->state=6; vars->return_timer=100;
        }
        break;
    case 6:
        math_approach_target_with_direction_mode(moby+0xF4,0,&vars->pitch_rate,g_path_pitch_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_path_pitch_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),PAL_SPEED(PER_SEC(DEG(720))),0);
        math_approach_target_with_direction_mode(moby+0xF0,0,&vars->roll_rate,g_path_roll_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),g_path_roll_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1)),PAL_SPEED(PER_SEC(DEG(720))),0);
        if(vars->back[M->command]!=-1 && fast_vec_dist(moby+0x10,g_hero.motion.pos)>15) {
            M->state=7; vars->moving=1;
        } else if(vars->back[M->command]==-1 && vec_distance_xy(moby+0x10,g_hero.motion.pos)>5) M->state=1;
        break;
    case 7:
        if(moby_move_along_path_pal(moby,vars->back[M->command],&vars->point_index)) {
            M->draw_dist=0; M->state=1; I(moby,0x98)=0;
        }
        break;
    }
    moby_turn_parts_toward_targets_pal(moby);
    FastVecSub(delta,moby+0x10,old_pos);
    moby_ride_from_poses((char *)vars+0x20,delta,old_rot,moby+0xF0);
}
