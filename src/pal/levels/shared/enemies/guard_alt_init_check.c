#include "include_asm.h"

#include "common.h"
#include "pvars/guard.h"
#include "structs/moby.h"
extern int math_random_int_below(int);
extern void moby_init_child_from_parent(char *,char *);
extern void moby_set_controller_speed_limits(char *,float,float,float,float);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended_pal(char *,int,int,int);
extern int FloatToInt(float);
extern void moby_update_ground_check(char *);
extern void moby_transform_joint_point(char *,int,void *);
extern void copy_matrix3x4(char *,void *);
extern void DeleteMoby(char *);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void SetDeathBits_pal(char *,int,int);
extern void guard_alt_alert_nearby(u8 *);
extern char g_camera_l13_position[];
extern float fast_vec_dist(void *, void *);
extern u8 *g_object_table_base __attribute__((section(".sdata")));

/* Sets up the second guard kind on its first frame from its path and settings, then keeps its
 * ground check, glow part and aim targets up to date; returns 1 when the guard is gone. (PAL) */
int guard_alt_init_check_pal(Moby *moby) {
    char mat[0x40] __attribute__((aligned(16)));
    GuardAltVars *vars = moby->pvars;
    int kind;
    if (!moby->state) {
        qcopy(vars->start_position,moby->position);
        vars->info.morph=1; vars->info.aim_height=1.25f;
        vars->shots_to_fire=vars->min_shots+math_random_int_below(4);
        vars->patrols=0; vars->has_noticed=0;
        if (math_random_int_below(2)) moby->flags|=0x8000;
        vars->reaction.state=0x1a; vars->reaction.behavior=3;
        vars->reaction.height=vars->reaction.radius=0.5f; vars->reaction.bounce=0.15f; vars->reaction.air_anim=0xb;
        if (vars->area_path!=-1) vars->reaction.area_path=vars->area_path;
        if (!vars->info.max_health) { vars->info.max_health=1; vars->info.health=1.0f; }
        vars->weapon=CreateMoby(0xea9);
        if ((char *)vars->weapon && *(short *)((char *)vars->weapon + 0xaa)==0xea9) {
            moby_init_child_from_parent((char *)vars->weapon,moby);
            *(unsigned short *)((char *)vars->weapon + 0x32)=(unsigned short)moby->draw_dist;
            *(unsigned short *)((char *)vars->weapon + 0x34)|=0x100;
        }
        vars->move.arrive_distance=0.5f;
        vars->move.clearance=0.2f; vars->move.radius=0.825f; vars->move.max_step_down=vars->move.max_step_up=0.4f;
        vars->move.max_slope=1.5707964897155762f; vars->move.walk_angle=0.523598849773407f;
        if (vars->on_curved_ground) {
            vars->move.flags|=4; vars->move.max_step_down=vars->move.max_step_up=0.7f;
            moby->flags|=0x100; vars->move.max_slope=12.56637191772461f;
            vars->move.arrive_distance=0.5f; vars->move.flags|=1;
        }
        if (vars->on_vehicle) { vars->move.flags|=5; vars->move.radius=0; vars->reaction.min_height=97.5f; }
        moby_set_controller_speed_limits(moby,0.0048f,0.120000005f,0.010053098f,1.0053098f);
        moby_set_state(moby,1,0);
        if (moby->next_seq!=13) anim_start_blended_pal(moby,13,0,0);
        kind=vars->idle_kind;
        if (kind==1) { moby_set_state(moby,2,0); if (moby->next_seq!=18) anim_start_blended_pal(moby,18,0,0); }
        else if (kind==2) { moby_set_state(moby,3,0); if (moby->next_seq!=kind) anim_start_blended_pal(moby,2,0,0); }
        if (vars->starts_in_behavior_4) moby_set_state(moby,1,4);
        if (vars->walk_path!=-1) {
            moby_set_state(moby,7,0); if (moby->next_seq!=2) anim_start_blended_pal(moby,2,0,0);
            moby_set_controller_speed_limits(moby,0.0024f,0.050000004f,0.010053098f,1.0053098f);
        }
        if (vars->is_hidden && vars->hiding_moby!=-1) moby_set_state(moby,28,6);
        if (vars->plays_rps) { moby_set_state(moby,9,0); if (moby->next_seq!=18) anim_start_blended_pal(moby,18,0,0); }
        if (vars->starts_absent) {
            moby->collision=0; moby->flags=(moby->flags|0x41)&0xefff;
            *(unsigned short *)((char *)vars->weapon + 0x34)|=0x41; *(unsigned short *)((char *)vars->weapon + 0x34)&=0xefff;
            *(int *)((char *)vars->weapon + 0x98)=0; moby_set_state(moby,1,8);
        }
        vars->info.unk_09=1; vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(12.0f);
    }
    if (moby->in_view && fast_vec_dist(moby->position,g_camera_l13_position)<24.0f) { moby_update_ground_check(moby); moby->shadow_range=22; }
    if ((char *)vars->weapon && *(short *)((char *)vars->weapon + 0xaa)==0xea9) {
        moby_transform_joint_point(moby,0,mat); copy_matrix3x4((char *)vars->weapon+0xc0,mat); qcopy((char *)vars->weapon+0x10,mat+0x30);
    }
    if (vars->info.morph==2) {
        if ((char *)vars->weapon && *(short *)((char *)vars->weapon + 0xaa)==0xea9) DeleteMoby((char *)vars->weapon);
        DeleteMoby(moby); return 1;
    }
    if (moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0)) guard_alt_alert_nearby((u8 *)moby);
    vars->target_in_patrol_area=weapon_select_aim_target(moby,vars->patrol_area,0.0f,0.0f,0,0);
    vars->target_in_leave_area=weapon_select_aim_target(moby,vars->leave_area,0.0f,0.0f,0,0);
    vars->target_near=weapon_select_aim_target(moby,vars->near_area,vars->near_range,0.0f,0,0);
    vars->target_far=weapon_select_aim_target(moby,vars->far_area,vars->far_range,0.0f,0,0);
    if (moby->position[2]<89.0f || (vars->on_vehicle && moby->position[2]<98.0f)) {
        if ((char *)vars->weapon && *(short *)((char *)vars->weapon + 0xaa)==0xea9) DeleteMoby((char *)vars->weapon);
        vars->info.health=0; SetDeathBits_pal(moby,0,3); return 1;
    }
    return 0;
}

