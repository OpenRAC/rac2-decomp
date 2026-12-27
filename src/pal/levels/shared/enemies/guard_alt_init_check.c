#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"

#include "pvars/guard.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *,int,int,int);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void SetDeathBits_pal(char *,int,int);
extern void guard_alt_alert_nearby(u8 *);
extern CameraSystem g_camera_l13;
extern Moby *g_moby_pool_start_l13 __attribute__((section(".sdata")));

/* Sets up the second guard kind on its first frame from its path and settings, then keeps its
 * ground check, glow part and aim targets up to date; returns 1 when the guard is gone. (PAL) */
int guard_alt_init_check_pal(Moby *obj) {
    char mat[0x40] __attribute__((aligned(16)));
    GuardAltVars *vars = obj->pvars;
    int kind;
    if (!obj->state) {
        qcopy(vars->start_position,obj->position);
        vars->info.morph=1; vars->info.aim_height=1.25f;
        vars->shots_to_fire=vars->min_shots+math_random_int_below(4);
        vars->patrols=0; vars->has_noticed=0;
        if (math_random_int_below(2)) obj->flags|=MOBY_MIRRORED;
        vars->reaction.state=0x1a; vars->reaction.behavior=3;
        vars->reaction.height=vars->reaction.radius=0.5f; vars->reaction.bounce=0.15f; vars->reaction.air_anim=0xb;
        if (vars->area_path!=-1) vars->reaction.area_path=vars->area_path;
        if (!vars->info.max_health) { vars->info.max_health=1; vars->info.health=1.0f; }
        vars->weapon=CreateMoby(MOBY_CLASS_GUARD_WEAPON);
        if (vars->weapon && vars->weapon->oclass==MOBY_CLASS_GUARD_WEAPON) {
            moby_init_child_from_parent(vars->weapon,obj);
            vars->weapon->draw_dist=(unsigned short)obj->draw_dist;
            vars->weapon->flags|=0x100;
        }
        vars->move.arrive_distance=0.5f;
        vars->move.clearance=0.2f; vars->move.radius=0.825f; vars->move.max_step_down=vars->move.max_step_up=0.4f;
        vars->move.max_slope=DEG(90); vars->move.walk_angle=DEG(30);
        if (vars->on_curved_ground) {
            vars->move.flags|=4; vars->move.max_step_down=vars->move.max_step_up=0.7f;
            obj->flags|=MOBY_OWN_MATRIX; vars->move.max_slope=DEG(720);
            vars->move.arrive_distance=0.5f; vars->move.flags|=1;
        }
        if (vars->on_vehicle) { vars->move.flags|=5; vars->move.radius=0; vars->reaction.min_height=97.5f; }
        moby_set_controller_speed_limits(obj,0.0048f,0.120000005f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        moby_set_state(obj,GUARD_STANDS,GUARD_CALM);
        if (obj->next_seq!=13) anim_start_blended_pal(obj,13,0,0);
        kind=vars->idle_kind;
        if (kind==1) { moby_set_state(obj, GUARD_ENDS_PATROL, GUARD_CALM); if (obj->next_seq!=18) anim_start_blended_pal(obj,18,0,0); }
        else if (kind==2) { moby_set_state(obj, GUARD_WALKS, GUARD_CALM); if (obj->next_seq!=kind) anim_start_blended_pal(obj,2,0,0); }
        if (vars->starts_in_behavior_4) moby_set_state(obj, GUARD_STANDS, GUARD_IS_HIT);
        if (vars->walk_path!=-1) {
            moby_set_state(obj,GUARD_RPS_ENDS_ROUND,GUARD_CALM); if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,0);
            moby_set_controller_speed_limits(obj,0.0024f,PAL_SPEED(PER_SEC(2.5f)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        }
        if (vars->is_hidden && vars->hiding_moby!=-1) moby_set_state(obj, GUARD_FOLLOWS_LEAVE_PATH, GUARD_LEAVES_HIDING);
        if (vars->plays_rps) { moby_set_state(obj, GUARD_LOOKS_AROUND, GUARD_CALM); if (obj->next_seq!=18) anim_start_blended_pal(obj,18,0,0); }
        if (vars->starts_absent) {
            obj->collision=0; obj->flags=(obj->flags|0x41)&0xefff;
            vars->weapon->flags|=0x41; vars->weapon->flags&=0xefff;
            vars->weapon->collision=0; moby_set_state(obj, GUARD_STANDS, GUARD_ABSENT);
        }
        vars->info.is_living=1; vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(12.0f);
    }
    if (obj->in_view && fast_vec_dist(obj->position,(char *)g_camera_l13.pos)<24.0f) { moby_update_ground_check(obj); obj->shadow_range=22; }
    if ((char *)vars->weapon && vars->weapon->oclass==MOBY_CLASS_GUARD_WEAPON) {
        moby_transform_joint_point(obj,0,mat); copy_matrix3x4(vars->weapon->rot_rows,mat); qcopy(vars->weapon->position,mat+0x30);
    }
    if (vars->info.morph==2) {
        if (vars->weapon && vars->weapon->oclass==MOBY_CLASS_GUARD_WEAPON) DeleteMoby(vars->weapon);
        DeleteMoby(obj); return 1;
    }
    if (moby_apply_damage_to_object_pal(obj,&vars->reaction.fade.timer,0)) guard_alt_alert_nearby(obj);
    vars->target_in_patrol_area=weapon_select_aim_target(obj,vars->patrol_area,0.0f,0.0f,0,0);
    vars->target_in_leave_area=weapon_select_aim_target(obj,vars->leave_area,0.0f,0.0f,0,0);
    vars->target_near=weapon_select_aim_target(obj,vars->near_area,vars->near_range,0.0f,0,0);
    vars->target_far=weapon_select_aim_target(obj,vars->far_area,vars->far_range,0.0f,0,0);
    if (obj->position[2]<89.0f || (vars->on_vehicle && obj->position[2]<98.0f)) {
        if (vars->weapon && vars->weapon->oclass==MOBY_CLASS_GUARD_WEAPON) DeleteMoby(vars->weapon);
        vars->info.health=0; SetDeathBits_pal(obj,0,3); return 1;
    }
    return 0;
}
