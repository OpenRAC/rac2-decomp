#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/hero.h"

/* trooper_legs_init_pal, the PAL copy of trooper_legs_init: the same C, where rename part_spawn_flying_fragment becomes part_spawn_flying_fragment_pal; rename part_spawn_damage_debris becomes part_spawn_damage_debris_pal; rename enemy_set_animation_state becomes enemy_set_animation_state_pal. */
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
extern Vec4 g_zero_vector_l09 MACRO_ADDR;
extern LevelPath *g_paths_l09[];
extern u8 g_trooper_param_defaults[] SDATA(D_L09_001B10D0);
extern float g_trooper_legs_scale __attribute__((sda));
extern float g_trooper_limit_turn_a __attribute__((sda)),g_trooper_limit_turn_b __attribute__((sda)),g_trooper_limit_turn_c __attribute__((sda)),g_trooper_limit_turn_d __attribute__((sda)),g_trooper_legs_acceleration __attribute__((sda)),g_trooper_default_param __attribute__((sda));
extern int FloatToInt(float),math_random_int_range(int,int);
extern u8 *part_spawn_flying_fragment_pal(void *,int,void *,void *,int,int,void *,void *,void *,float);
extern int part_spawn_damage_debris_pal(void *,void *,void *);
extern void FastVecSub(void *,void *,void *),enemy_set_animation_state_pal(void *,int,int,int);
/* Initialises a new trooper legs object: sets its tuning values, creates the linked torso and arm effect mobys, and starts its first path and animation (PAL). */
void trooper_legs_init_pal(Moby *moby) {
    TrooperVars *vars=moby->pvars;
    Moby *torso;
    TrooperTorsoVars *torso_vars; float transform[16]; float pos[4]; int i,j; BreakableParts *parameters; u8 stage; float acceleration; int animation=9; float slow=0.006f;
    moby->scale*=g_trooper_legs_scale;
    vars->reaction.state=14;
    vars->reaction.behavior=animation;
    vars->reaction.small_anim=18;
    vars->reaction.big_anim=17;
    vars->reaction.death_anim=20;
    vars->reaction.tumble_anim=255;
    vars->reaction.speed=PAL_SPEED(PER_SEC(22));
    vars->reaction.rise_speed=PAL_SPEED(PER_SEC(7));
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
    acceleration=g_trooper_legs_acceleration*PAL_ACCEL(PER_SEC_SQ(1));
    vars->move.walk_anim=12;vars->move.run_anim=11;
    first=g_trooper_limit_turn_a*PAL_ACCEL(PER_SEC_SQ(1));second=g_trooper_limit_turn_b*PAL_SPEED(PER_SEC(1));third=g_trooper_limit_turn_c*PAL_ACCEL(DEG_PER_SEC_SQ(1));
    fourth=g_trooper_limit_turn_d*PAL_SPEED(DEG_PER_SEC(1));
    vars->move.radius=0.7f;vars->move.clearance=0.5f;vars->move.max_step_up=0.5f;vars->move.max_step_down=1.0f;
    vars->move.max_slope=DEG(45);vars->move.walk_angle=DEG(20);
    vars->move.gravity=acceleration;
    moby_set_controller_speed_limits(moby,first,second,third,fourth); }
    vars->move.flags|=0x80;vars->move.weave_angle=0;vars->move.max_anim_speed=3.0f;
    vars->move.weave_max_frames=0;vars->move.weave_min_frames=0;vars->move.anim_base_speed=0;
    if(vars->after_entry_path!=-1)path_compute_segment_lengths_l01(g_paths_l09[vars->after_entry_path]);
    if(vars->start_path!=-1)path_compute_segment_lengths_l01(g_paths_l09[vars->start_path]);
    if(vars->fight_path!=-1)path_compute_segment_lengths_l01(g_paths_l09[vars->fight_path]);
    torso=CreateMoby(MOBY_CLASS_MEGACORP_TROOPER_TORSO);
    if(torso) {
        vars->torso=torso;torso->draw_dist=(u16)moby->draw_dist;torso->update_dist=moby->update_dist;
        torso->light=moby->light;torso->glow_color=moby->glow_color;torso->in_view=1;
        torso->scale*=g_trooper_legs_scale;
        moby_transform_joint_to_world(moby,0,torso->position);qcopy(torso->rot,moby->rot);
        torso_vars=torso->pvars;torso_vars->info=vars->info;
        torso_vars->info.health=vars->info.health;torso_vars->info.max_health=(u16)vars->info.max_health;torso_vars->info.weight=vars->info.weight;
        torso_vars->info.unk_0F=stage;torso_vars->info.aim_height=0.7f;torso_vars->info.radius=2;torso_vars->info.unk_2D=1;torso_vars->info.look_height=3;torso_vars->info.morph=1;torso_vars->legs=moby;
        moby_transform_joint_point(moby,0,transform);copy_matrix3x4(torso->rot_rows,transform);
        refresh_moby_spatial_bounds(torso);mat_normalize_columns(torso->rot_rows);refresh_moby_spatial_bounds_from_basis(torso);
        for(i=0;i<2;i++) {
            Moby *child;
            moby_transform_joint_to_world(vars->torso,i,pos);FastVecSub(pos,pos,vars->torso->position);
            child=part_spawn_flying_fragment_pal(vars->torso,MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2,pos,&g_zero_vector_l09,0,0,&g_zero_vector_l09,&g_zero_vector_l09,&g_zero_vector_l09,0);
            if(child && child->oclass==MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2 && child->state!=MOBY_FREE && child->state!=MOBY_DELETED) {
                child->draw_dist=(u16)moby->draw_dist;*(u8 **)((u8 *)vars+0x2F0+i*4)=child;child->flags|=MOBY_NO_UPDATE;
            }
        }
        parameters=&torso_vars->parts;
        for(j=0;j<10;j++)parameters->thresholds[j]=g_trooper_param_defaults[j];
        switch(rand()%3) {
        case 0:parameters->thresholds[4]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters->thresholds[8]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 1:parameters->thresholds[5]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters->thresholds[9]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 2:parameters->thresholds[7]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);break;
        }
        part_spawn_damage_debris_pal(vars->torso,&torso_vars->parts,&torso_vars->info);{ Moby *partner=vars->torso;partner->parts_left&=0xFCFF; }
    }
    if(vars->wake_flags&1) {
        vars->wake_flags=(vars->wake_flags|1)&0xFD;
        if(vars->starts_unseen) {
            Moby *partner; u8 **slots; int k;
            moby->in_view=0;moby->collision=0;moby->flags=(moby->flags|MOBY_HIDDEN)&0xEFFF;
            partner=vars->torso;
            if(partner && partner->oclass==MOBY_CLASS_MEGACORP_TROOPER_TORSO && partner->state!=MOBY_FREE && partner->state!=MOBY_DELETED) {
                partner->flags|=MOBY_HIDDEN;vars->torso->in_view=0;vars->torso->collision=0;vars->torso->flags&=0xEFFF;
            }
            slots=(u8 **)vars->arms;
            for(k=0;k<2;k++) {
                Moby *child=slots[k];
                if(child && child->oclass==MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2 && child->state!=MOBY_FREE && child->state!=MOBY_DELETED) {
                    child->flags|=MOBY_HIDDEN;slots[k][0x31]=0;
                }
            }
            vars->command=0;vars->hidden=1;moby->flags|=MOBY_NO_UPDATE;
        }
    }
    if(vars->shoot_range<10.0f)vars->shoot_range=g_trooper_default_param;
    enemy_select_path(moby,vars->start_path,-1);shared_counter_release(moby);*vars->shooters=0;
    if(vars->entry_path!=-1) {
        vars->path=vars->entry_path;vars->move.flags|=4;moby_set_state(moby,1,TROOPER_SLEEPS);
        if(coll_probe_ground_height_below(moby->position,0,0.5f)<moby->position[2]-vars->move.max_step_down-0.1f)
            enemy_set_animation_state_pal(moby,2,0,math_random_int_range(5,10));
        else
            enemy_set_animation_state_pal(moby,13,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    } else {
        int state;moby_set_state(moby,TROOPER_STANDS,TROOPER_SLEEPS);state=rand()&1;
        enemy_set_animation_state_pal(moby,state,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    }
}
