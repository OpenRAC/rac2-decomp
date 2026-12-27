#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/hero.h"
/* security_robot_update_pal, the PAL copy of security_robot_update: the same C, where rename turret_enemy_update becomes turret_enemy_update_pal; rename security_robot_play_idle becomes security_robot_play_idle_pal; rename anim_start_blended becomes anim_start_blended_pal; rename moby_start_anim_fast becomes moby_start_anim_fast_pal; rename moby_aim_at_target_offset becomes moby_aim_at_target_offset_pal; rename moby_turn_toward_target_l01 becomes moby_turn_toward_target_l01_pal; rename moby_start_anim_slow becomes moby_start_anim_slow_pal; rename AimAtGroupEntityInCone becomes AimAtGroupEntityInCone_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal; rename security_robot_try_start_attack becomes security_robot_try_start_attack_pal; rename coll_check_move_to_point becomes coll_check_move_to_point_pal; rename moby_step_at_own_position_factor becomes moby_step_at_own_position_factor_pal; .... */
#include "pvars/security_robot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void security_robot_deactivate(char *);
extern int g_hollow_world_l11;
extern void turret_enemy_update_pal(char *);
extern void security_robot_play_idle_pal(char *);
extern void security_robot_finish_frame(char *);
extern void security_robot_damage_along_arm_swing(char *);
extern void moby_start_anim_fast_pal(char *);
extern void moby_start_anim_slow_pal(char *);
extern int security_robot_try_start_attack_pal(char *);
extern int AimAtGroupEntityInCone_pal(char *);
extern void security_robot_pick_wander_point(char *,char *);
extern void security_robot_destroy_held_item_pal(char *,void *);
extern char *arena_get_center_point(Moby *);
extern int arena_is_point_in_polygon(Moby *,void *);
extern void moby_set_anim_type_three_pal(char *,int,int);
extern void anim_start_blended_pal(char *,int,int,int);
extern void moby_aim_at_target_offset_pal(char *,void *);
extern int moby_turn_toward_target_l01_pal(char *,void *);
extern int moby_turn_toward_target_and_step_pal(char *,void *,float);
extern int coll_check_move_to_point_pal(char *,void *);
extern int moby_step_at_own_position_factor_pal(char *,float);
extern void part_spawn_masked_debris_pal(char *,int,void *,float,float,float,float,int);
extern int moby_call_helper_with_blocks_pal(char *);
extern int moby_step_at_own_position_pal(char *);

/* Per-frame update of the Joba security robot: picks its target (held item or hero), turns and
   walks toward it per state, starts attacks, and handles the death launch (PAL: 50 Hz timings). */
void security_robot_update_pal(Moby *self)
{
    float target[4], temp[4], matrix[16];
    SecurityRobotVars *state;
    char *point, *p;
    float angle, difference, distance, time, old, turn;
    int flags = 0, i;
    state=self->pvars;
    if (self->state==1) return;
    if (state->active && !g_hollow_world_l11 &&
        self->state!=18 && self->state!=17) return;
    turret_enemy_update_pal(self);
    if (self->state==1) return;
    if (state->alert_kind==0) {
        unsigned char phase;
        state->partner=0;
        phase=self->behavior;
        if (phase!=0 && phase!=2 && phase!=1 && phase!=7 && phase!=8) security_robot_play_idle_pal(self);
    }
    if (state->partner) vec_copy(target, (state->partner->position));
    else vec_copy(target, &g_hero.motion);
    if (state->active) {
        FastVecSub(temp,target,self->position);
        point=self->position;
        angle=0.0f;
        difference=vec_get_heading_angle(self,temp,state->last_target);
    } else {
        float x=target[0], y=target[1];
        point=self->position;
        x-=self->position[0];
        y-=self->position[1];
        angle=fast_arc_tan(x,y);
        difference=FastDiffRots(angle,self->rot[2]);
    }
    distance=fast_vec_dist(point,target);
    switch (self->behavior) {
    case SECURITY_ROBOT_WANDERS:
        if (flag_set_second_pending(self)) {
            p=arena_get_center_point(self->parent);
            if (self->next_seq!=3) anim_start_blended_pal(self,3,0,8);
            self->command=0;
            security_robot_pick_wander_point(self,p);
            self->state_time=10000;
        }
        if (self->command==1 && self->state_time>250) {
            int choice=math_random_int_below(2);
            switch(choice) {
            case 0: if (self->next_seq!=1) anim_start_blended_pal(self,1,0,8); break;
            case 1: if (self->next_seq!=0) anim_start_blended_pal(self,0,0,8); break;
            }
            self->state_time=math_random_int_below(83);
        }
        if (state->alert_kind) moby_start_anim_fast_pal(self);
        if (self->command==0) {
            p=((char *)state->goal);
            if (vec_distance_squared_xy(point,p)<4.0f) self->command=1;
            if (state->active) moby_aim_at_target_offset_pal(self,p);
            else moby_turn_toward_target_l01_pal(self,p);
        } else {
            if (state->active) moby_aim_at_target_offset_pal(self,point);
            else moby_turn_toward_target_l01_pal(self,point);
        }
        break;
    case SECURITY_ROBOT_GESTURES:
        if (self->anim_flags&MOBY_ANIM_ENDED) moby_start_anim_slow_pal(self);
        break;
    case SECURITY_ROBOT_AIMS:
        if (state->active) moby_aim_at_target_offset_pal(self,target);
        else if (!AimAtGroupEntityInCone_pal(self)) {
            switch(self->seq) {
            case 2: moby_turn_toward_target_l01_pal(self,target); break;
            case 3: moby_turn_toward_target_and_step_pal(self,target,state->turn_speed); break;
            }
        }
        break;
    case SECURITY_ROBOT_FIGHTS:
        if (distance>14.0f) moby_start_anim_fast_pal(self);
        else if (!security_robot_try_start_attack_pal(self)) {
            if (distance<4.0f && difference<DEG_PER_SEC(900)) moby_set_state(self,SECURITY_ROBOT_BACKS_AWAY,-1);
            else if (self->state==SECURITY_ROBOT_BACKS_AWAY && distance>5.0f) moby_set_state(self,SECURITY_ROBOT_CIRCLES,-1);
        }
        break;
    case SECURITY_ROBOT_IS_PUSHED:
        if (state->active) coll_check_move_to_point_pal(self,target);
        else moby_step_at_own_position_factor_pal(self,angle);
        break;
    case SECURITY_ROBOT_IS_HIT:
        flags=moby_dispatch_action_by_kind(self,&state->reaction.fade.timer);
        if (state->info.health<=1.0f && state->child) {
            vec_copy(temp, (state->child->position));
            security_robot_destroy_held_item_pal(self,temp);
        }
        if (state->info.health<=0.0f && !state->part_2B0.attached) {
            FastMemSet(&state->part_2B0,0,0x40);
            AttachManipulator(self,3,&state->part_2B0);
            state->part_2B0.scale_on=1;
            state->part_2B0.scale.f[2]=0.0001f;
            state->part_2B0.scale.f[1]=0.0001f;
            state->part_2B0.scale.f[0]=0.0001f;
            vec_random_direction(temp,PAL_SPEED(PER_SEC(1)),0.060000002f);
            part_spawn_masked_debris_pal(self,0x20,temp,3.0f,6.0f,3.0f,6.0f,255);
            if (state->active && !math_random_int_below(2)) {
                moby_set_state(self,18,8);
                return;
            }
        }

        if ((flags&1) || (state->info.health<=0.0f && self->state_time>50)) {
            self->collision=0;
            moby_set_anim_type_three_pal(self,0,-1);
            part_queue_moby_for_glow(self,0,security_robot_deactivate);
        }
        break;
    }
    switch (self->state) {
    case SECURITY_ROBOT_STANDS:
        if (flag_set_first_pending(self)) {
            self->command=0;
            if (self->next_seq!=0) anim_start_blended_pal(self,0,0,0);
            self->state_time=0;
        }
        if (self->command==0) {
            if (state->mode<self->state_time) {
                if (self->next_seq!=3) anim_start_blended_pal(self,3,0,8);
                self->command=1;
                break;
            }
        }
        if (self->command==1) {
            if (arena_is_point_in_polygon(self->parent,point)) moby_set_state(self,4,SECURITY_ROBOT_WANDERS);
            moby_turn_toward_target_l01_pal(self,arena_get_center_point(self->parent));
        }
        break;
    case SECURITY_ROBOT_RUNS:
        if (flag_set_first_pending(self)) self->state_time=0;
        if (distance<4.0f || self->state_time>375 || state->move.blocked_frames>=26) moby_start_anim_fast_pal(self);
        break;
    case SECURITY_ROBOT_WALKS:
        if (distance>14.0f) {
            moby_set_controller_speed_limits(self,PAL_ACCEL(PER_SEC_SQ(20)),0.124000005f,PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(1440))));
            moby_set_state(self,SECURITY_ROBOT_RUNS,SECURITY_ROBOT_AIMS);
            if (self->next_seq!=3) anim_start_blended_pal(self,3,0,8);
        } else if (distance<4.0f || state->move.blocked_frames>=26) moby_start_anim_slow_pal(self);
        break;
    case SECURITY_ROBOT_CIRCLES:
        time=moby_get_anim_value(self);
        turn=vec_normalized_direction_dot(self,target);
        if (turn>0.01f) {
            moby_set_state(self,SECURITY_ROBOT_SIDESTEPS_RIGHT,-1);
            if (self->next_seq!=5) anim_start_blended_pal(self,5,0,8);
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        } else if (turn< -0.01f) {
            moby_set_state(self,SECURITY_ROBOT_SIDESTEPS_LEFT,-1);
            if (self->next_seq!=4) anim_start_blended_pal(self,4,0,8);
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        } else if (distance<4.0f) {moby_set_state(self,SECURITY_ROBOT_BACKS_AWAY,-1);}
        else if (time<2.0f) {
            moby_set_controller_speed_limits(self,PAL_ACCEL(PER_SEC_SQ(20)),PAL_SPEED(PER_SEC(2)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(1440))));
            if (state->active) moby_aim_at_target_offset_pal(self,target);
            else moby_turn_toward_target_l01_pal(self,target);
        } else if (time>10.0f && moby_get_anim_value(self)<17.0f) {
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        } else if (time<20.0f) {
            if (state->active) moby_aim_at_target_offset_pal(self,target);
            else moby_turn_toward_target_l01_pal(self,target);
        } else {
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        }
        break;
    case SECURITY_ROBOT_SIDESTEPS_LEFT:
        if (vec_normalized_direction_dot(self,target)> -0.01f) {
            moby_set_state(self,SECURITY_ROBOT_CIRCLES,-1);
            if (self->next_seq!=6) anim_start_blended_pal(self,6,0,8);
            if (state->active) moby_call_helper_with_blocks_pal(self);else moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self)>5.0f) {
            old=state->move.walk_angle;state->move.walk_angle=DEG(1);
            if (state->active) coll_check_move_to_point_pal(self,target);else moby_step_at_own_position_factor_pal(self,angle);
            state->move.walk_angle=old;
        }
        break;
    case SECURITY_ROBOT_SIDESTEPS_RIGHT:
        if (vec_normalized_direction_dot(self,target)<0.01f) {
            moby_set_state(self,SECURITY_ROBOT_CIRCLES,-1);
            if (self->next_seq!=6) anim_start_blended_pal(self,6,0,8);
            if (state->active) moby_call_helper_with_blocks_pal(self);else moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self)>5.0f) {
            old=state->move.walk_angle;state->move.walk_angle=DEG(1);
            if (state->active) coll_check_move_to_point_pal(self,target);else moby_step_at_own_position_factor_pal(self,angle);
            state->move.walk_angle=old;
        }
        break;
    case SECURITY_ROBOT_BACKS_AWAY:
        if (flag_set_first_pending(self) && self->next_seq!=1) anim_start_blended_pal(self,1,0,8);
        if (state->active) coll_check_move_to_point_pal(self,target);else moby_step_at_own_position_factor_pal(self,angle);
    case 15: case 16:
        if (flags&2) security_robot_play_idle_pal(self);
        break;
    case 13: case 14:
        if (self->anim_flags&MOBY_ANIM_ENDED) {
            state->has_fired=0;
            if (g_hero.damage_source_moby==self) {
                moby_set_state(self,SECURITY_ROBOT_LAUGHS,SECURITY_ROBOT_GESTURES);
                if (self->next_seq!=7) anim_start_blended_pal(self,7,0,8);
            } else security_robot_play_idle_pal(self);
        }
        security_robot_damage_along_arm_swing(self);
        break;
    case 18:
        if (flag_set_first_pending(self)) {
            FastVecSub(state->move.velocity,arena_get_center_point(self->parent),point);
            state->move.velocity[2]=0;
            vec_scale_to_length(state->move.velocity,state->move.velocity,math_random_float_range(3.0f,5.0f)*PAL_SPEED(PER_SEC(1)));
            state->active=0;
            for(i=0;i<3;i++) {
                float *spin=state->turn_center;
                spin[i]=math_random_float_range(240.0f,720.0f)*PAL_SPEED(DEG_PER_SEC(1));
                qcopy_nc((char *)matrix+i*16,(char *)self+0xC0+i*16);
            }
            mat_get_euler_angles(matrix,self->rot);
            if (self->next_seq!=13) anim_start_blended_pal(self,13,0,25);
            self->flags&=~MOBY_IS_TARGET;
        }
        { float gravity=state->move.gravity;
          state->move.velocity[2]=state->move.velocity[2]-gravity; }
        hero_set_control_motion_and_step(self,state->move.velocity);
        FastVecScale(state->turn_center,state->turn_center,0.98f);
        *(VecQuad *)matrix=0;
        matrix[2]=state->info.aim_height;
        vec_copy(temp, matrix);
        moby_rotate_about_point(self,temp,state->turn_center[0],state->turn_center[1],state->turn_center[2]);
        euler_rotation_basis(self->rot_rows,self->rot);
        p=arena_get_center_point(self->parent);
        if (self->position[2]<*(float *)(p+8)+5.0f || !math_random_int_below(450) || self->state_time>300) {
            self->collision=0;
            moby_set_anim_type_three_pal(self,0,-1);
            part_queue_moby_for_glow(self,0,security_robot_deactivate);
        }
        break;
    }
    security_robot_finish_frame(self);
}
