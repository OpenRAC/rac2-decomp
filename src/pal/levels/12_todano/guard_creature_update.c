#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void squirrel_alert_group(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern int point_in_path_xy(void *,void *,int,float);
extern void value_set_and_smooth_pal(void *,void *,int,int,float);
extern CameraSystem g_camera_l12;
extern LevelPath *g_paths_l12[];
extern float g_guard_zone_range __attribute__((sda));

/* Sets up the object's AI parameters on its first update, then refreshes its target state and
   clears it when the target leaves the object's zone. */
void guard_creature_update_pal(Moby *creature) {
    MutantSquirrelVars *vars=creature->pvars;
    if(!creature->state) {
        creature->pclass->type=5;
        creature->flags|=MOBY_IS_TARGET;
        vars->info.look_range=FloatToInt(15.0f);vars->info.look_height=FloatToInt(6.0f);
        vars->info.is_living=1;
        vars->reaction.state=8; vars->reaction.behavior=3; vars->reaction.small_anim=11; vars->reaction.big_anim=11;
        vars->reaction.death_anim=13; vars->reaction.tumble_anim=14;
        vars->reaction.speed=0.20000002f; vars->reaction.rise_speed=0.10000001f;
        vars->reaction.gravity=PAL_ACCEL(PER_SEC_SQ(20));
        vars->reaction.fall_gravity=0.012f; vars->reaction.drag=0.006f;
        vars->reaction.radius=0.5f; vars->reaction.height=0.5f; vars->reaction.bounce=0.4f;
        vars->reaction.small_top_time=7; vars->reaction.small_land_time=10; vars->reaction.big_top_time=7; vars->reaction.big_land_time=10; vars->reaction.death_top_time=8; vars->reaction.death_land_time=12;
        if(vars->range==0) vars->range=16;
        if(vars->fade_frames==0) vars->fade_frames=24;
        if(vars->unk_140) vars->info.health=1;
        vars->info.weight=3;
        qcopy_nc(vars->velocity_step,creature->position);
        vars->move.body_turns[0]=&vars->joint1_turn;vars->move.body_turns[1]=&vars->joint0_turn;
        vars->move.arrive_distance=1;vars->move.clearance=0.25f;vars->move.radius=0.5f;
        vars->move.max_step_up=0.4f;vars->move.max_step_down=0.4f;
        vars->move.max_slope=DEG(45);vars->move.walk_angle=DEG(30);
        vars->move.gravity=PAL_ACCEL(PER_SEC_SQ(20));
        if(vars->jump_path!=-1) moby_set_state(creature,14,5);
        else if(vars->start_path==-1) {
            moby_set_state(creature,SQUIRREL_STANDS,0);
            if(creature->next_seq) anim_start_blended_pal(creature,0,0,0);
        } else {
            moby_set_state(creature,SQUIRREL_WAITS,4);
            if(creature->next_seq!=14) anim_start_blended_pal(creature,14,0,0);
            creature->position[2]+=4;creature->collision=0;
            creature->flags=(creature->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
    }
    if(creature->in_view && fast_vec_dist(creature->position,g_camera_l12.pos)<24) {moby_update_ground_check(creature);creature->shadow_range=22;}
    if(moby_apply_damage_to_object_pal(creature,&vars->reaction.fade.timer,0)) squirrel_alert_group(creature);
    vars->sees_target=weapon_select_aim_target(creature,-1,0,0,vars->range,3);
    if(vars->aim.moby) vars->target_368=(void *)vars->aim.moby; else vars->target_368=g_hero.moby;
    if(vars->sees_target==1) {
        float zone_range=g_guard_zone_range;
        if(vars->zone!=-1) {
            LevelPath *zone_info=g_paths_l12[vars->zone];
            if(!point_in_path_xy(vars->aim.moby->position,zone_info->points,zone_info->count,zone_range)) vars->sees_target=0;
        }
    }
    value_set_and_smooth_pal(creature,&vars->aim_turn,1,1,g_guard_zone_range);
}
