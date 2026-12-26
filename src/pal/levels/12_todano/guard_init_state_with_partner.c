#include "names.h"
/* func_PAL_L12_004184A0, the PAL copy of func_L12_004135A8: the same C, where rename func_L02_0032B468 becomes func_PAL_L02_0032D5F8; rename func_002B3380 becomes func_PAL_002B3F18; rename func_L12_00412E50 becomes func_PAL_L12_00417C90. */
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
extern u8 *part_spawn_flying_fragment_pal(void *,int,void *,void *,int,int,void *,void *,void *,float);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern float path_l01_compute_segment_lengths(u8 *);
extern int part_spawn_damage_debris_pal(void *,void *,void *),enemy_select_path(void *,int,int);
extern void FastVecSub(void *,void *,void *), shared_counter_release(void *), moby_set_state(void *,int,int), guard_switch_animation_pal(void *,int,int,int);
/* Sets up a guard: fills its movement and animation tuning, creates its flame partner object and the two hand children, picks its path and puts it in its first state (PAL: 50 Hz rates). */
void guard_init_state_with_partner_pal(Moby *moby) {
    u8 *vars=moby->pvars, *flame,*flame_vars; InitBytes bytes=g_guard_init_bytes; float pos[4]; int i,j; u8 *parameters; float acceleration; int animation=9; float slow=0.006f;
    moby->scale*=g_guard_child_scale;
    *(u8 *)&((GuardVars *)vars)->move.max_slope=14;
    *(int *)((GuardVars *)vars)->move.body_turns=animation;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0x61)=18;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0x62)=17;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0x66)=20;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0x67)=255;
    ((GuardVars *)vars)->move.max_turn_speed=0.44000003f;
    ((GuardVars *)vars)->move.accel=0.14000002f;
    ((GuardVars *)vars)->move.braking=slow;
    ((GuardVars *)vars)->move.max_speed=0.012f;
    ((GuardVars *)vars)->move.gravity=slow;
    *(float *)&((GuardVars *)vars)->move.area_path=0.4f;
    *(u8 *)&((GuardVars *)vars)->move.wall_point[3]=5;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0xBD)=animation;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0xBE)=4;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0xBF)=7;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0xC2)=10;
    *(u8 *)((u8 *)((GuardVars *)vars) + 0xC3)=17;
    *(float *)((GuardVars *)vars)->move.unk_40=((GuardVars *)vars)->head_turn.manip.offset[0];
    ((GuardVars *)vars)->move.velocity[2]=0.45f;
    ((GuardVars *)vars)->info.weight=3;
    *(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2]=0;
    *(u8 **)((GuardVars *)vars)->head_turn.manip.quat=0;
    *(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[1]=0;
    ((GuardVars *)vars)->move.walk_angle=0.7f;
    ((GuardVars *)vars)->move.arrive_distance=0.7f;
    ((GuardVars *)vars)->info.aim_height=1.7f;
    ((GuardVars *)vars)->info.radius=2;
    ((GuardVars *)vars)->info.morph=1;
    ((GuardVars *)vars)->info.unk_2D=0;
    ((GuardVars *)vars)->info.unk_0F=8;
    ((GuardVars *)vars)->info.look_range=FloatToInt(25.0f);((GuardVars *)vars)->info.look_height=FloatToInt(16.0f);
    { float first,second,third,fourth;
    acceleration=g_guard_acceleration*0.00040000002f;
    *(u8 *)&((GuardVars *)vars)->reaction.own_class_damage=12;*(u8 *)((u8 *)((GuardVars *)vars) + 0x1E9)=11;
    second=g_guard_anim_rate_b*0.020000001f;third=g_guard_anim_rate_c*6.981318e-06f;
    fourth=g_guard_anim_rate_d*0.0003490659f;first=g_guard_anim_rate_a*0.00040000002f;
    ((GuardVars *)vars)->move.speed=0.7f;((GuardVars *)vars)->move.turn_velocity=0.5f;*(float *)&((GuardVars *)vars)->move.unk_B8=0.5f;*(float *)&((GuardVars *)vars)->move.last_frame=0.5f;
    *(float *)&((GuardVars *)vars)->move.ground_frames=0.7853982448577881f;*(float *)&((GuardVars *)vars)->move.weave_timer=0.349065899848938f;
    ((GuardVars *)vars)->move.weave_angle=acceleration;
    moby_set_controller_speed_limits(moby,first,second,third,fourth); }
    *(int *)&((GuardVars *)vars)->move.walk_anim|=0x80;((GuardVars *)vars)->reaction.spin[3]=0;((GuardVars *)vars)->reaction.spin[1]=3.0f;
    *(u16 *)&((GuardVars *)vars)->reaction.unk_A0[4]=0;*(u16 *)&((GuardVars *)vars)->reaction.unk_A0[2]=0;((GuardVars *)vars)->reaction.spin[0]=0;
    if(((GuardVars *)vars)->follows_shield!=-1)path_l01_compute_segment_lengths(g_path_zone_table[((GuardVars *)vars)->follows_shield]);
    if(((GuardVars *)vars)->leave_area!=-1)path_l01_compute_segment_lengths(g_path_zone_table[((GuardVars *)vars)->leave_area]);
    if(((GuardVars *)vars)->target_in_leave_area!=-1)path_l01_compute_segment_lengths(g_path_zone_table[((GuardVars *)vars)->target_in_leave_area]);
    flame=CreateMoby(0x114B);
    if(flame) {
        *(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2]=flame;((Moby *)flame)->draw_dist=(u16)moby->draw_dist;((Moby *)flame)->update_dist=moby->update_dist;
        ((Moby *)flame)->light=moby->light;((Moby *)flame)->glow_color=moby->glow_color;((Moby *)flame)->in_view=1;
        ((Moby *)flame)->scale*=g_guard_child_scale;
        moby_transform_joint_to_world(moby,0,((Moby *)flame)->position);qcopy(((Moby *)flame)->rot,moby->rot);
        flame_vars=((Moby *)flame)->pvars;*(InitBlock *)&((TrooperTorsoVars *)flame_vars)->info.health=*(InitBlock *)&((GuardVars *)vars)->info.health;
        ((TrooperTorsoVars *)flame_vars)->info.health=((GuardVars *)vars)->info.health;((TrooperTorsoVars *)flame_vars)->info.max_health=*(u16 *)&((GuardVars *)vars)->info.max_health;((TrooperTorsoVars *)flame_vars)->info.weight=((GuardVars *)vars)->info.weight;
        ((TrooperTorsoVars *)flame_vars)->info.aim_height=0.7f;((TrooperTorsoVars *)flame_vars)->info.unk_0F=4;((TrooperTorsoVars *)flame_vars)->info.radius=2;((TrooperTorsoVars *)flame_vars)->info.look_height=3;((TrooperTorsoVars *)flame_vars)->info.unk_2D=1;((TrooperTorsoVars *)flame_vars)->legs=moby;
        for(i=0;i<2;i++) {
            Moby *child;
            moby_transform_joint_to_world(*(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2],i,pos);FastVecSub(pos,pos,*(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2]+0x10);
            child=part_spawn_flying_fragment_pal(*(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2],0xD66,pos,g_zero_l12_vec,0,0,g_zero_l12_vec,g_zero_l12_vec,g_zero_l12_vec,0);
            if(child && child->oclass==0xD66 && child->state!=254 && child->state!=253) {
                child->draw_dist=(u16)moby->draw_dist;*(u8 **)(((u8 *)((GuardVars *)vars)->head_turn.manip.quat)+i*4)=child;child->flags|=2;
            }
        }
        parameters=((u8 *)((TrooperTorsoVars *)flame_vars)->parts.thresholds);
        for(j=0;j<10;j++)parameters[j]=bytes.bytes[j];
        switch(func_001163B0()%3) {
        case 0:parameters[4]=FloatToInt((2.0f/ ((GuardVars *)vars)->info.max_health)*255.0f);parameters[8]=FloatToInt((1.0f/ ((GuardVars *)vars)->info.max_health)*255.0f);break;
        case 1:parameters[5]=FloatToInt((2.0f/ ((GuardVars *)vars)->info.max_health)*255.0f);parameters[9]=FloatToInt((1.0f/ ((GuardVars *)vars)->info.max_health)*255.0f);break;
        case 2:parameters[7]=FloatToInt((2.0f/ ((GuardVars *)vars)->info.max_health)*255.0f);break;
        }
        part_spawn_damage_debris_pal(*(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2],((TrooperTorsoVars *)flame_vars)->parts.thresholds,&((TrooperTorsoVars *)flame_vars)->info.health);{ u8 *partner=*(u8 **)&((GuardVars *)vars)->head_turn.manip.quat[2];*(u16 *)(partner+0x7C)&=0xFCFF; }
    }
    if(*(u8 *)((u8 *)((GuardVars *)vars) + 0x302) && !(*(u8 *)((u8 *)((GuardVars *)vars) + 0x302)&2))*(u8 *)((u8 *)((GuardVars *)vars) + 0x302)=1;
    enemy_select_path(moby,((GuardVars *)vars)->leave_area,-1);shared_counter_release(moby);**(int **)&((GuardVars *)vars)->head_turn.manip.scale[1]=0;
    if(((GuardVars *)vars)->walk_path!=-1) {
        *(int *)&((GuardVars *)vars)->charge_angle=((GuardVars *)vars)->walk_path;*(int *)&((GuardVars *)vars)->move.walk_anim|=4;moby_set_state(moby,1,1);
        guard_switch_animation_pal(moby,13,0,math_random_int_range(10,20));
        ((GuardVars *)vars)->charges=((GuardVars *)vars)->starts_absent;
    } else {
        int state;moby_set_state(moby,5,1);state=func_001163B0()&1;
        guard_switch_animation_pal(moby,state,0,math_random_int_range(10,20));
        ((GuardVars *)vars)->charges=((GuardVars *)vars)->starts_absent;
    }
}
