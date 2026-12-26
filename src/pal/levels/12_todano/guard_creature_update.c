#include "include_asm.h"

#include "common.h"
#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern u8 *g_moby_list_start __attribute__((sda));
extern u16 *g_moby_l12_group_lists[];
extern u16 g_slot_timer_reset_value __attribute__((sda));
extern u8 *g_tracked_object_ptr __attribute__((sda));
extern u8 *g_second_tracked_object __attribute__((sda));
extern int FloatToInt(float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void squirrel_alert_group(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern int point_in_path_xy(void *,void *,int,float);
extern void value_set_and_smooth_pal(void *,void *,int,int,float);
extern u8 g_hero_prev_position[];
extern u8 *g_path_zone_table[];
extern float g_guard_zone_range __attribute__((sda));
extern u8 g_item_owned_flags[] __attribute__((sda));

/* Sets up the object's AI parameters on its first update, then refreshes its target state and
   clears it when the target leaves the object's zone. */
void guard_creature_update_pal(Moby *moby) {
    MutantSquirrelVars *vars=moby->pvars;
    if(!moby->state) {
        moby->pclass->type=5;
        moby->flags|=MOBY_IS_TARGET;
        vars->info.look_range=FloatToInt(15.0f);vars->info.look_height=FloatToInt(6.0f);
        vars->info.unk_09=1;
        vars->reaction.state=8; vars->reaction.behavior=3; vars->reaction.small_anim=11; vars->reaction.big_anim=11;
        vars->reaction.death_anim=13; vars->reaction.tumble_anim=14;
        vars->reaction.speed=0.20000002f; vars->reaction.rise_speed=0.10000001f;
        vars->reaction.gravity=0.008f;
        vars->reaction.fall_gravity=0.012f; vars->reaction.drag=0.006f;
        vars->reaction.radius=0.5f; vars->reaction.height=0.5f; vars->reaction.bounce=0.4f;
        vars->reaction.small_top_time=7; vars->reaction.small_land_time=10; vars->reaction.big_top_time=7; vars->reaction.big_land_time=10; vars->reaction.death_top_time=8; vars->reaction.death_land_time=12;
        if(vars->range==0) vars->range=16;
        if(vars->fade_frames==0) vars->fade_frames=24;
        if(vars->unk_140) vars->info.health=1;
        vars->info.weight=3;
        qcopy_nc(vars->velocity_step,moby->position);
        vars->move.body_turns[0]=&vars->joint1_turn;vars->move.body_turns[1]=&vars->joint0_turn;
        vars->move.arrive_distance=1;vars->move.clearance=0.25f;vars->move.radius=0.5f;
        vars->move.max_step_up=0.4f;vars->move.max_step_down=0.4f;
        vars->move.max_slope=0.78539824f;vars->move.walk_angle=0.52359885f;
        vars->move.gravity=0.008f;
        if(vars->jump_path!=-1) moby_set_state(moby,14,5);
        else if(vars->start_path==-1) {
            moby_set_state(moby,1,0);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        } else {
            moby_set_state(moby,9,4);
            if(moby->next_seq!=14) anim_start_blended_pal(moby,14,0,0);
            moby->position[2]+=4;moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_hero_prev_position)<24) {moby_update_ground_check(moby);moby->shadow_range=22;}
    if(moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0)) squirrel_alert_group(moby);
    vars->sees_target=weapon_select_aim_target(moby,-1,0,0,vars->range,3);
    if((void *)vars->aim.moby) vars->target_368=(void *)vars->aim.moby; else vars->target_368=g_hero.moby;
    if(vars->sees_target==1) {
        float range=g_guard_zone_range;
        if(vars->zone!=-1) {
            u8 *zone=g_path_zone_table[vars->zone];
            if(!point_in_path_xy(vars->aim.moby->position,zone+0x10,*(int *)zone,range)) vars->sees_target=0;
        }
    }
    value_set_and_smooth_pal(moby,&vars->aim_turn,1,1,g_guard_zone_range);
}
