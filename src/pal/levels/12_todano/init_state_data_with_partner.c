#include "common.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* InitStateDataWithPartner_pal, the PAL copy of InitStateDataWithPartner: the same C, where rename part_spawn_flying_fragment becomes part_spawn_flying_fragment_pal; rename part_spawn_damage_debris becomes part_spawn_damage_debris_pal; rename guard_switch_animation becomes guard_switch_animation_pal. */
#include "moby_classes.h"
#include "pvars/trooper.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "game/math.h"
#include "pal_units.h"

typedef struct { u8 bytes[16]; } InitBytes;

typedef struct { float data[12]; } InitBlock;

extern InitBytes g_guard_init_bytes;
extern Vec4 g_zero_vector_l12 MACRO_ADDR;
extern LevelPath *g_paths_l12[];
extern float g_guard_child_scale __attribute__((sda));
extern float g_guard_anim_rate_a __attribute__((sda)),g_guard_anim_rate_b __attribute__((sda)),g_guard_anim_rate_c __attribute__((sda)),g_guard_anim_rate_d __attribute__((sda)),g_guard_acceleration __attribute__((sda));
extern u8 *part_spawn_flying_fragment_pal(void *,int,void *,void *,int,int,void *,void *,void *,float);
extern int part_spawn_damage_debris_pal(void *,void *,void *);
extern void guard_switch_animation_pal(void *,int,int,int);
/* Sets up a guard: fills its movement and animation tuning, creates its torso and the two arms, picks its path and puts it in its first state (PAL: 50 Hz rates). */
void InitStateDataWithPartner_pal(Moby *moby) {
    TrooperVars *vars=moby->pvars; Moby *torso; TrooperTorsoVars *torso_vars; InitBytes bytes=g_guard_init_bytes; float pos[4]; int i,j; u8 *parameters; float acceleration; int animation=9; float slow=0.006f;
    moby->scale*=g_guard_child_scale;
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
    vars->reaction.big_top_time=4;
    vars->reaction.big_land_time=7;
    vars->reaction.death_top_time=10;
    vars->reaction.death_land_time=17;
    vars->reaction.min_height=vars->hit_height;
    vars->reaction.own_class_damage=0.45f;
    vars->info.weight=3;
    vars->torso=0;
    vars->arms[0]=0;
    vars->arms[1]=0;
    vars->reaction.radius=0.7f;
    vars->reaction.height=0.7f;
    vars->info.aim_height=1.7f;
    vars->info.radius=2;
    vars->info.morph=1;
    vars->info.unk_2D=0;
    vars->info.unk_0F=8;
    vars->info.look_range=FloatToInt(25.0f);vars->info.look_height=FloatToInt(16.0f);
    { float first,second,third,fourth;
    acceleration=g_guard_acceleration*0.00040000002f;
    vars->move.walk_anim=12;vars->move.run_anim=11;
    second=g_guard_anim_rate_b*0.020000001f;third=g_guard_anim_rate_c*6.981318e-6f;
    fourth=g_guard_anim_rate_d*0.0003490659f;first=g_guard_anim_rate_a*0.00040000002f;
    vars->move.radius=0.7f;vars->move.clearance=0.5f;vars->move.max_step_up=0.5f;vars->move.max_step_down=0.5f;
    vars->move.max_slope=DEG(45);vars->move.walk_angle=DEG(20);
    vars->move.gravity=acceleration;
    moby_set_controller_speed_limits(moby,first,second,third,fourth); }
    vars->move.flags|=0x80;vars->move.weave_angle=0;vars->move.max_anim_speed=3.0f;
    vars->move.weave_max_frames=0;vars->move.weave_min_frames=0;vars->move.anim_base_speed=0;
    if(vars->after_entry_path!=-1)path_compute_segment_lengths_l01(g_paths_l12[vars->after_entry_path]);
    if(vars->start_path!=-1)path_compute_segment_lengths_l01(g_paths_l12[vars->start_path]);
    if(vars->fight_path!=-1)path_compute_segment_lengths_l01(g_paths_l12[vars->fight_path]);
    torso=CreateMoby(MOBY_CLASS_TROOPER_TORSO);
    if(torso) {
        vars->torso=torso;torso->draw_dist=(u16)moby->draw_dist;torso->update_dist=moby->update_dist;
        torso->light=moby->light;torso->glow_color=moby->glow_color;torso->in_view=1;
        torso->scale*=g_guard_child_scale;
        moby_transform_joint_to_world(moby,0,torso->position);qcopy(torso->rot,moby->rot);
        torso_vars=torso->pvars;*(InitBlock *)&torso_vars->info.health=*(InitBlock *)&vars->info.health;
        torso_vars->info.health=vars->info.health;torso_vars->info.max_health=vars->info.max_health;torso_vars->info.weight=vars->info.weight;
        torso_vars->info.aim_height=0.7f;torso_vars->info.unk_0F=4;torso_vars->info.radius=2;torso_vars->info.look_height=3;torso_vars->info.unk_2D=1;torso_vars->legs=moby;
        for(i=0;i<2;i++) {
            Moby *child;
            moby_transform_joint_to_world(vars->torso,i,pos);FastVecSub(pos,pos,vars->torso->position);
            child=part_spawn_flying_fragment_pal(vars->torso,0xD66,pos,&g_zero_vector_l12,0,0,&g_zero_vector_l12,&g_zero_vector_l12,&g_zero_vector_l12,0);
            if(child && child->oclass==MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2 && child->state!=MOBY_FREE && child->state!=MOBY_DELETED) {
                child->draw_dist=(u16)moby->draw_dist;*(u8 **)(((u8 *)vars->arms)+i*4)=child;child->flags|=MOBY_NO_UPDATE;
            }
        }
        parameters=(torso_vars->parts.thresholds);
        for(j=0;j<10;j++)parameters[j]=bytes.bytes[j];
        switch(rand()%3) {
        case 0:parameters[4]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[8]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 1:parameters[5]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);parameters[9]=FloatToInt((1.0f/ vars->info.max_health)*255.0f);break;
        case 2:parameters[7]=FloatToInt((2.0f/ vars->info.max_health)*255.0f);break;
        }
        part_spawn_damage_debris_pal(vars->torso,torso_vars->parts.thresholds,&torso_vars->info.health);{ Moby *partner=vars->torso;partner->parts_left&=0xFCFF; }
    }
    if(vars->wake_flags && !(vars->wake_flags&2))vars->wake_flags=1;
    enemy_select_path(moby,vars->start_path,-1);shared_counter_release(moby);*vars->shooters=0;
    if(vars->entry_path!=-1) {
        vars->path=vars->entry_path;vars->move.flags|=4;moby_set_state(moby, 1, TROOPER_SLEEPS);
        guard_switch_animation_pal(moby,13,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    } else {
        int state;moby_set_state(moby, TROOPER_STANDS, TROOPER_SLEEPS);state=rand()&1;
        guard_switch_animation_pal(moby,state,0,math_random_int_range(10,20));
        vars->area=vars->sleep_area;
    }
}
