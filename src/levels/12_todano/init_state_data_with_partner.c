#include "common.h"
#include "pvars/trooper.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/gameplay.h"

typedef struct { u8 bytes[16]; } InitBytes;
typedef struct { float data[12]; } InitBlock;
extern InitBytes g_guard_init_bytes;
extern u8 g_zero_l12_vec[] MACRO_ADDR;
extern void *g_path_zone_table[];
extern float g_guard_child_scale __attribute__((sda));
extern float g_guard_anim_rate_a __attribute__((sda)),g_guard_anim_rate_b __attribute__((sda)),g_guard_anim_rate_c __attribute__((sda)),g_guard_anim_rate_d __attribute__((sda)),g_guard_acceleration __attribute__((sda));
extern int rand(void);

extern void guard_switch_animation(void *,int,int,int);
/* Sets up a creature moby on creation: its stats and animations, then it spawns a helper moby
   (moby class 4427) with two small child mobies attached to it. */
void InitStateDataWithPartner(Moby *creature) {
    TrooperVars *vars=creature->pvars;
    Moby *torso;
    TrooperTorsoVars *torso_vars; InitBytes init_bytes=g_guard_init_bytes; float attach_pos[4]; int child_index,byte_index; u8 *parameters; float acceleration; int animation=9; float slow=0.004166666883975267f;
    creature->scale*=g_guard_child_scale;
    *(u8 *)&vars->reaction.state=14;
    vars->reaction.behavior=animation;
    vars->reaction.small_anim=18;
    vars->reaction.big_anim=17;
    vars->reaction.death_anim=20;
    vars->reaction.tumble_anim=255;
    vars->reaction.speed=0.36666667461395264f;
    vars->reaction.rise_speed=0.11666667461395264f;
    vars->reaction.gravity=slow;
    vars->reaction.fall_gravity=0.008333333767950535f;
    vars->reaction.drag=slow;
    *(f32 *)&vars->reaction.bounce=0.4f;
    *(u8 *)&vars->reaction.small_top_time=5;
    vars->reaction.small_land_time=animation;
    vars->reaction.big_top_time=4;
    vars->reaction.big_land_time=7;
    vars->reaction.death_top_time=10;
    vars->reaction.death_land_time=17;
    vars->reaction.min_height=vars->hit_height;
    vars->reaction.own_class_damage=0.45f;
    vars->info.weight=3;
    vars->torso=0;
    vars->arms[0]=0;
    *(void **)&vars->arms[1]=0;
    vars->reaction.radius=0.7f;
    vars->reaction.height=0.7f;
    vars->info.aim_height=1.7f;
    vars->info.radius=2;
    vars->info.morph=1;
    vars->info.unk_2D=0;
    vars->info.unk_0F=8;
    vars->info.look_range=FloatToInt(25.0f);vars->info.look_height=FloatToInt(16.0f);
    { float value_a,value_b,value_c,value_d;
    acceleration=g_guard_acceleration*0.00027777778450399637f;
    *(u8 *)&vars->move.walk_anim=12;vars->move.run_anim=11;
    value_b=g_guard_anim_rate_b*0.01666666753590107f;value_c=g_guard_anim_rate_c*0.000004848137454391923f;
    value_d=g_guard_anim_rate_d*0.0002908882452175021f;value_a=g_guard_anim_rate_a*0.00027777778450399637f;
    vars->move.radius=0.7f;vars->move.clearance=0.5f;*(f32 *)&vars->move.max_step_up=0.5f;*(f32 *)&vars->move.max_step_down=0.5f;
    *(f32 *)&vars->move.max_slope=0.7853982448577881f;*(f32 *)&vars->move.walk_angle=0.349065899848938f;
    vars->move.gravity=acceleration;
    moby_set_controller_speed_limits(creature,value_a,value_b,value_c,value_d); }
    *(s32 *)&vars->move.flags|=0x80;vars->move.weave_angle=0;vars->move.max_anim_speed=3.0f;
    *(u16 *)&vars->move.weave_max_frames=0;*(u16 *)&vars->move.weave_min_frames=0;vars->move.anim_base_speed=0;
    if(vars->after_entry_path!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->after_entry_path]);
    if(vars->start_path!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->start_path]);
    if(vars->fight_path!=-1)path_l01_compute_segment_lengths(g_path_zone_table[vars->fight_path]);
    torso=CreateMoby(0x114B /* moby class 4427 */);
    if(torso) {
        vars->torso=torso;torso->draw_dist=(u16)creature->draw_dist;torso->update_dist=creature->update_dist;
        torso->light=creature->light;torso->glow_color=creature->glow_color;torso->in_view=1;
        torso->scale*=g_guard_child_scale;
        moby_transform_joint_to_world(creature,0,torso->position);qcopy(torso->rot,creature->rot);
        torso_vars=torso->pvars;*(InitBlock *)&torso_vars->info.health=*(InitBlock *)&vars->info.health;
        torso_vars->info.health=vars->info.health;torso_vars->info.max_health=(u16)vars->info.max_health;torso_vars->info.weight=vars->info.weight;
        torso_vars->info.aim_height=0.7f;torso_vars->info.unk_0F=4;torso_vars->info.radius=2;torso_vars->info.look_height=3;torso_vars->info.unk_2D=1;torso_vars->legs=creature;
        for(child_index=0;child_index<2;child_index++) {
            Moby *child;
            moby_transform_joint_to_world(vars->torso,child_index,attach_pos);FastVecSub(attach_pos,attach_pos,vars->torso->position);
            child=part_spawn_flying_fragment(vars->torso,0xD66,attach_pos,g_zero_l12_vec,0,0,g_zero_l12_vec,g_zero_l12_vec,g_zero_l12_vec,0);
            if(child && child->oclass==0xD66 && child->state!=MOBY_FREE && child->state!=MOBY_DELETED) {
                child->draw_dist=(u16)creature->draw_dist;*(u8 **)(((u8 *)vars->arms)+child_index*4)=child;child->flags|=MOBY_NO_UPDATE;
            }
        }
        parameters=((u8 *)torso_vars->parts.thresholds);
        for(byte_index=0;byte_index<10;byte_index++)parameters[byte_index]=init_bytes.bytes[byte_index];
        switch(rand()%3) {
        case 0:parameters[4]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[8]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 1:parameters[5]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[9]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 2:parameters[7]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);break;
        }
        part_spawn_damage_debris(vars->torso,torso_vars->parts.thresholds,&torso_vars->info.health);{ u8 *partner=vars->torso;*(u16 *)(partner+0x7C)&=0xFCFF; }
    }
    if(vars->wake_flags && !(vars->wake_flags&2))vars->wake_flags=1;
    enemy_select_path(creature,vars->start_path,-1);shared_counter_release(creature);**(s32 **)&vars->shooters=0;
    if(vars->entry_path!=-1) {
        *(s32 *)&vars->path=vars->entry_path;*(s32 *)&vars->move.flags|=4;moby_set_state(creature, 1, TROOPER_SLEEPS);
        guard_switch_animation(creature,13,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    } else {
        int state;moby_set_state(creature, TROOPER_STANDS, TROOPER_SLEEPS);state=rand()&1;
        guard_switch_animation(creature,state,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    }
}
