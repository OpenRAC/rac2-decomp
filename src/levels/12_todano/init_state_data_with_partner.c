#include "common.h"
#include "pvars/guard.h"
#include "pvars/trooper.h"
#include "structs/moby.h"

typedef struct { u8 bytes[16]; } InitBytes;
typedef struct { float data[12]; } InitBlock;
extern InitBytes g_guard_init_bytes;
extern u8 g_zero_l12_vec[] MACRO_ADDR;
extern void *g_path_zone_table[];
extern float g_guard_child_scale __attribute__((sda));
extern float g_guard_anim_rate_a __attribute__((sda)),g_guard_anim_rate_b __attribute__((sda)),g_guard_anim_rate_c __attribute__((sda)),g_guard_anim_rate_d __attribute__((sda)),g_guard_acceleration __attribute__((sda));
extern int FloatToInt(float),func_001163B0(void),math_random_int_range(int,int);
extern u8 *part_spawn_flying_fragment(void *,int,void *,void *,int,int,void *,void *,void *,float);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern float path_l01_compute_segment_lengths(u8 *);
extern int part_spawn_damage_debris(void *,void *,void *),enemy_select_path(void *,int,int);
extern void FastVecSub(void *,void *,void *), shared_counter_release(void *), moby_set_state(void *,int,int), guard_switch_animation(void *,int,int,int);
/* Sets up a creature moby on creation: its stats and animations, then it spawns a helper moby
   (moby class 4427) with two small child mobies attached to it. */
void InitStateDataWithPartner(Moby *creature) {
    GuardVars *vars=creature->pvars;
    Moby *spawned;
    TrooperTorsoVars *spawned_vars; InitBytes init_bytes=g_guard_init_bytes; float attach_pos[4]; int child_index,byte_index; u8 *parameters; float acceleration; int animation=9; float slow=0.004166666883975267f;
    creature->scale*=g_guard_child_scale;
    *(u8 *)&vars->move.max_slope=14;
    *(s32 *)vars->move.body_turns=animation;
    *(u8 *)((u8 *)vars + 0x61)=18;
    *(u8 *)((u8 *)vars + 0x62)=17;
    *(u8 *)((u8 *)vars + 0x66)=20;
    *(u8 *)((u8 *)vars + 0x67)=255;
    vars->move.max_turn_speed=0.36666667461395264f;
    vars->move.accel=0.11666667461395264f;
    vars->move.braking=slow;
    vars->move.max_speed=0.008333333767950535f;
    vars->move.gravity=slow;
    *(f32 *)&vars->move.area_path=0.4f;
    *(u8 *)&vars->move.wall_point[3]=5;
    *(u8 *)((u8 *)vars + 0xBD)=animation;
    *(u8 *)((u8 *)vars + 0xBE)=4;
    *(u8 *)((u8 *)vars + 0xBF)=7;
    *(u8 *)((u8 *)vars + 0xC2)=10;
    *(u8 *)((u8 *)vars + 0xC3)=17;
    *(f32 *)vars->move.unk_40=vars->head_turn.manip.offset[0];
    vars->move.velocity[2]=0.45f;
    vars->info.weight=3;
    *(void **)&vars->head_turn.manip.quat[2]=0;
    *(void **)vars->head_turn.manip.quat=0;
    *(void **)&vars->head_turn.manip.quat[1]=0;
    vars->move.walk_angle=0.7f;
    vars->move.arrive_distance=0.7f;
    vars->info.aim_height=1.7f;
    vars->info.radius=2;
    vars->info.morph=1;
    vars->info.unk_2D=0;
    vars->info.unk_0F=8;
    vars->info.look_range=FloatToInt(25.0f);vars->info.look_height=FloatToInt(16.0f);
    { float value_a,value_b,value_c,value_d;
    acceleration=g_guard_acceleration*0.00027777778450399637f;
    *(u8 *)&vars->reaction.own_class_damage=12;*(u8 *)((u8 *)vars + 0x1E9)=11;
    value_b=g_guard_anim_rate_b*0.01666666753590107f;value_c=g_guard_anim_rate_c*0.000004848137454391923f;
    value_d=g_guard_anim_rate_d*0.0002908882452175021f;value_a=g_guard_anim_rate_a*0.00027777778450399637f;
    vars->move.speed=0.7f;vars->move.turn_velocity=0.5f;*(f32 *)&vars->move.unk_B8=0.5f;*(f32 *)&vars->move.last_frame=0.5f;
    *(f32 *)&vars->move.ground_frames=0.7853982448577881f;*(f32 *)&vars->move.weave_timer=0.349065899848938f;
    vars->move.weave_angle=acceleration;
    moby_set_controller_speed_limits(creature,value_a,value_b,value_c,value_d); }
    *(s32 *)&vars->move.walk_anim|=0x80;vars->reaction.spin[3]=0;vars->reaction.spin[1]=3.0f;
    *(u16 *)&vars->reaction.unk_A0[4]=0;*(u16 *)&vars->reaction.unk_A0[2]=0;vars->reaction.spin[0]=0;
    if(vars->follows_shield!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->follows_shield]);
    if(vars->leave_area!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->leave_area]);
    if(vars->target_in_leave_area!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->target_in_leave_area]);
    spawned=CreateMoby(0x114B /* moby class 4427 */);
    if(spawned) {
        *(void **)&vars->head_turn.manip.quat[2]=spawned;spawned->draw_dist=(u16)creature->draw_dist;spawned->update_dist=creature->update_dist;
        spawned->light=creature->light;spawned->glow_color=creature->glow_color;spawned->in_view=1;
        spawned->scale*=g_guard_child_scale;
        moby_transform_joint_to_world(creature,0,spawned->position);qcopy(spawned->rot,creature->rot);
        spawned_vars=spawned->pvars;*(InitBlock *)&spawned_vars->info.health=*(InitBlock *)&vars->info.health;
        spawned_vars->info.health=vars->info.health;spawned_vars->info.max_health=(u16)vars->info.max_health;spawned_vars->info.weight=vars->info.weight;
        spawned_vars->info.aim_height=0.7f;spawned_vars->info.unk_0F=4;spawned_vars->info.radius=2;spawned_vars->info.look_height=3;spawned_vars->info.unk_2D=1;spawned_vars->legs=creature;
        for(child_index=0;child_index<2;child_index++) {
            Moby *child;
            moby_transform_joint_to_world(*(void **)&vars->head_turn.manip.quat[2],child_index,attach_pos);FastVecSub(attach_pos,attach_pos,((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x10);
            child=part_spawn_flying_fragment(*(void **)&vars->head_turn.manip.quat[2],0xD66,attach_pos,g_zero_l12_vec,0,0,g_zero_l12_vec,g_zero_l12_vec,g_zero_l12_vec,0);
            if(child && child->oclass==0xD66 && child->state!=MOBY_FREE && child->state!=MOBY_DELETED) {
                child->draw_dist=(u16)creature->draw_dist;*(u8 **)(((u8 *)vars->head_turn.manip.quat)+child_index*4)=child;child->flags|=MOBY_NO_UPDATE;
            }
        }
        parameters=((u8 *)spawned_vars->parts.thresholds);
        for(byte_index=0;byte_index<10;byte_index++)parameters[byte_index]=init_bytes.bytes[byte_index];
        switch(func_001163B0()%3) {
        case 0:parameters[4]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[8]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 1:parameters[5]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[9]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 2:parameters[7]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);break;
        }
        part_spawn_damage_debris(*(void **)&vars->head_turn.manip.quat[2],spawned_vars->parts.thresholds,&spawned_vars->info.health);{ u8 *partner=*(void **)&vars->head_turn.manip.quat[2];*(u16 *)(partner+0x7C)&=0xFCFF; }
    }
    if(*(u8 *)((u8 *)vars + 0x302) && !(*(u8 *)((u8 *)vars + 0x302)&2))*(u8 *)((u8 *)vars + 0x302)=1;
    enemy_select_path(creature,vars->leave_area,-1);shared_counter_release(creature);**(s32 **)&vars->head_turn.manip.scale[1]=0;
    if(vars->walk_path!=-1) {
        *(s32 *)&vars->charge_angle=vars->walk_path;*(s32 *)&vars->move.walk_anim|=4;moby_set_state(creature,1,1);
        guard_switch_animation(creature,13,0,math_random_int_range(10,20));
        vars->charges=vars->starts_absent;
    } else {
        int state;moby_set_state(creature,5,1);state=func_001163B0()&1;
        guard_switch_animation(creature,state,0,math_random_int_range(10,20));
        vars->charges=vars->starts_absent;
    }
}
