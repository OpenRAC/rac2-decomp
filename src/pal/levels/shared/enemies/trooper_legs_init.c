#include "names.h"
/* func_PAL_L09_003FC670, the PAL copy of func_L09_003F7CE0: the same C, where rename func_L02_0032B468 becomes func_PAL_L02_0032D5F8; rename func_002B3380 becomes func_PAL_002B3F18; rename func_L09_003F7518 becomes func_PAL_L09_003FBDF0. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
typedef struct { float data[12]; } InitBlock;
extern u8 g_default_particle_vec[] MACRO_ADDR;
extern void *g_path_l09_table[];
extern u8 g_trooper_param_defaults[] SDATA(D_L09_001B10D0);
extern float g_trooper_legs_scale __attribute__((sda));
extern float g_trooper_limit_turn_a __attribute__((sda)),g_trooper_limit_turn_b __attribute__((sda)),g_trooper_limit_turn_c __attribute__((sda)),g_trooper_limit_turn_d __attribute__((sda)),g_trooper_legs_acceleration __attribute__((sda)),g_trooper_default_param __attribute__((sda));
extern int FloatToInt(float),func_001163B0(void),math_random_int_range(int,int);
extern u8 *part_spawn_flying_fragment_pal(void *,int,void *,void *,int,int,void *,void *,void *,float);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern float path_l01_compute_segment_lengths(void *);
extern int part_spawn_damage_debris_pal(void *,void *,void *),enemy_select_path(void *,int,int);
extern void moby_transform_joint_point(void *,int,void *), copy_matrix3x4(void *,void *), func_002A0F48(void *), mat_normalize_columns(void *), func_002A10E8(void *);
extern void FastVecSub(void *,void *,void *),shared_counter_release(void *),moby_set_state(void *,int,int),enemy_set_animation_state_pal(void *,int,int,int);
extern float coll_probe_ground_height_below(void *,int,float);
/* Initialises a new trooper legs object: sets its tuning values, creates the linked torso and arm effect mobys, and starts its first path and animation (PAL). */
void trooper_legs_init_pal(Moby *moby) {
    TrooperVars *vars=moby->pvars;
    Moby *torso;
    TrooperTorsoVars *torso_vars; float transform[16]; float pos[4]; int i,j; u8 *parameters; u8 stage; float acceleration; int animation=9; float slow=0.006f;
    moby->scale*=g_trooper_legs_scale;
    vars->reaction.state=14;
    vars->reaction.behavior=animation;
    vars->reaction.small_anim=18;
    vars->reaction.big_anim=17;
    vars->reaction.death_anim=20;
    vars->reaction.tumble_anim=255;
    vars->reaction.speed=0.44000003f;
    vars->reaction.rise_speed=0.14000002f;
    vars->reaction.gravity=slow;
    vars->reaction.fall_gravity=0.012f;
    vars->reaction.drag=slow;
    vars->reaction.bounce=0.4f;
    vars->reaction.small_top_time=5;
    vars->reaction.small_land_time=animation;
    stage=4;
    vars->reaction.big_land_time=7;
    vars->reaction.death_top_time=10;
    vars->reaction.death_land_time=17;
    vars->reaction.min_height=vars->hit_height;
    vars->reaction.own_class_damage=0.45f;
    vars->torso=0;
    vars->arms[0]=0;
    vars->arms[1]=0;
    vars->reaction.radius=0.7f;
    vars->reaction.height=0.7f;
    vars->reaction.big_top_time=stage;
    vars->info.weight=3;
    vars->info.aim_height=1.7f;
    vars->info.unk_0F=8;
    vars->info.radius=2;
    vars->info.unk_2D=0;
    vars->info.morph=1;
    vars->info.look_range=FloatToInt(25.0f);vars->info.look_height=FloatToInt(16.0f);
    { float first,second,third,fourth;
    acceleration=g_trooper_legs_acceleration*0.00040000002f;
    vars->move.walk_anim=12;vars->move.run_anim=11;
    first=g_trooper_limit_turn_a*0.00040000002f;second=g_trooper_limit_turn_b*0.020000001f;third=g_trooper_limit_turn_c*6.981318e-06f;
    fourth=g_trooper_limit_turn_d*0.0003490659f;
    vars->move.radius=0.7f;vars->move.clearance=0.5f;vars->move.max_step_up=0.5f;vars->move.max_step_down=1.0f;
    vars->move.max_slope=0.7853982448577881f;vars->move.walk_angle=0.349065899848938f;
    vars->move.gravity=acceleration;
    moby_set_controller_speed_limits(moby,first,second,third,fourth); }
    vars->move.flags|=0x80;vars->move.weave_angle=0;vars->move.max_anim_speed=3.0f;
    vars->move.weave_max_frames=0;vars->move.weave_min_frames=0;vars->move.anim_base_speed=0;
    if(vars->after_entry_path!=-1)path_l01_compute_segment_lengths(g_path_l09_table[vars->after_entry_path]);
    if(vars->start_path!=-1)path_l01_compute_segment_lengths(g_path_l09_table[vars->start_path]);
    if(vars->fight_path!=-1)path_l01_compute_segment_lengths(g_path_l09_table[vars->fight_path]);
    torso=CreateMoby(0xD0E);
    if(torso) {
        vars->torso=torso;torso->draw_dist=(u16)moby->draw_dist;torso->update_dist=moby->update_dist;
        torso->light=moby->light;torso->glow_color=moby->glow_color;torso->in_view=1;
        torso->scale*=g_trooper_legs_scale;
        moby_transform_joint_to_world(moby,0,torso->position);qcopy(torso->rot,moby->rot);
        torso_vars=torso->pvars;*(InitBlock *)&torso_vars->info=*(InitBlock *)&vars->info;
        torso_vars->info.health=vars->info.health;torso_vars->info.max_health=(u16)vars->info.max_health;torso_vars->info.weight=vars->info.weight;
        torso_vars->info.unk_0F=stage;torso_vars->info.aim_height=0.7f;torso_vars->info.radius=2;torso_vars->info.unk_2D=1;torso_vars->info.look_height=3;torso_vars->info.morph=1;torso_vars->legs=moby;
        moby_transform_joint_point(moby,0,transform);copy_matrix3x4(torso->rot_rows,transform);
        func_002A0F48(torso);mat_normalize_columns(torso->rot_rows);func_002A10E8(torso);
        for(i=0;i<2;i++) {
            Moby *child;
            moby_transform_joint_to_world(vars->torso,i,pos);FastVecSub(pos,pos,vars->torso->position);
            child=part_spawn_flying_fragment_pal(vars->torso,0xD66,pos,g_default_particle_vec,0,0,g_default_particle_vec,g_default_particle_vec,g_default_particle_vec,0);
            if(child && child->oclass==0xD66 && child->state!=254 && child->state!=253) {
                child->draw_dist=(u16)moby->draw_dist;*(u8 **)((u8 *)vars+0x2F0+i*4)=child;child->flags|=2;
            }
        }
        parameters=&torso_vars->parts;
        for(j=0;j<10;j++)parameters[j]=g_trooper_param_defaults[j];
        switch(func_001163B0()%3) {
        case 0:parameters[4]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[8]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 1:parameters[5]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[9]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 2:parameters[7]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);break;
        }
        part_spawn_damage_debris_pal(vars->torso,&torso_vars->parts,&torso_vars->info);{ Moby *partner=vars->torso;partner->parts_left&=0xFCFF; }
    }
    if(vars->wake_flags&1) {
        vars->wake_flags=(vars->wake_flags|1)&0xFD;
        if(vars->starts_unseen) {
            Moby *partner; u8 **slots; int k;
            moby->in_view=0;moby->collision=0;moby->flags=(moby->flags|1)&0xEFFF;
            partner=vars->torso;
            if(partner && partner->oclass==0xD0E && partner->state!=254 && partner->state!=253) {
                partner->flags|=1;vars->torso->in_view=0;vars->torso->collision=0;vars->torso->flags&=0xEFFF;
            }
            slots=(u8 **)vars->arms;
            for(k=0;k<2;k++) {
                Moby *child=slots[k];
                if(child && child->oclass==0xD66 && child->state!=254 && child->state!=253) {
                    child->flags|=1;slots[k][0x31]=0;
                }
            }
            vars->command=0;vars->hidden=1;moby->flags|=2;
        }
    }
    if(vars->shoot_range<10.0f)vars->shoot_range=g_trooper_default_param;
    enemy_select_path(moby,vars->start_path,-1);shared_counter_release(moby);*vars->shooters=0;
    if(vars->entry_path!=-1) {
        vars->path=vars->entry_path;vars->move.flags|=4;moby_set_state(moby,1,1);
        if(coll_probe_ground_height_below(moby->position,0,0.5f)<moby->position[2]-vars->move.max_step_down-0.1f)
            enemy_set_animation_state_pal(moby,2,0,math_random_int_range(5,10));
        else
            enemy_set_animation_state_pal(moby,13,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    } else {
        int state;moby_set_state(moby,5,1);state=func_001163B0()&1;
        enemy_set_animation_state_pal(moby,state,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    }
}
