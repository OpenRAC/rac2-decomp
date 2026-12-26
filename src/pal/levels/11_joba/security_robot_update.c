#include "names.h"
/* func_PAL_L11_0044D030, the PAL copy of func_L11_004475A0: the same C, where rename func_L11_004484A8 becomes func_PAL_L11_0044DF38; rename func_L11_00448908 becomes func_PAL_L11_0044E398; rename func_002A7470 becomes func_PAL_002A7E68; rename func_L02_003D1588 becomes func_PAL_L02_003D55D8; rename func_L02_00333438 becomes func_PAL_L02_00335630; rename func_L01_00321178 becomes func_PAL_L01_00323068; rename func_L02_003D1610 becomes func_PAL_L02_003D5660; rename func_L11_00449C70 becomes func_PAL_L11_0044F730; rename func_002B4FF0 becomes func_PAL_002B5BA8; rename func_L11_00448AA8 becomes func_PAL_L11_0044E538; rename func_L11_00340500 becomes func_PAL_L11_00342578; rename func_002B5278 becomes func_PAL_002B5E30; .... */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SecurityRobotPalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0xF8];
    /* 0x12C */ f32 gravity;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0x4C];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x1C];
    /* 0x1A0 */ f32 motion[4];
    /* 0x1B0 */ u8 pad_1B0[0x101];
    /* 0x2B1 */ u8 unk_2B1;
    /* 0x2B2 */ u8 unk_2B2;
    /* 0x2B3 */ u8 pad_2B3[0x1D];
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x14];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x40];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ void *partner;
    /* 0x354 */ void *unk_354;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ u8 pad_35C[0xA];
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ s16 unk_368;
    /* 0x36A */ u8 pad_36A[0x2];
    /* 0x36C */ s16 mode;
    /* 0x36E */ s16 active;
} SecurityRobotPalVars;

typedef int Quadword __attribute__((mode(TI)));
extern void security_robot_deactivate(char *);
extern int g_hero_l11_input_blocked;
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
extern float vec_normalized_direction_dot(char *,void *);
extern char *arena_get_center_point(int);
extern int arena_is_point_in_polygon(int,void *);
extern void moby_set_anim_type_three_pal(char *,int,int);
extern void part_queue_moby_for_glow(char *,int,void *);
extern void FastVecSub(void *,void *,void *);
extern float vec_get_heading_angle(char *,void *,void *);
extern float fast_arc_tan(float,float);
extern float FastDiffRots(float,float);
extern float fast_vec_dist(void *,void *);
extern float vec_distance_squared_xy(void *,void *);
extern int flag_set_second_pending(char *);
extern int flag_set_first_pending(char *);
extern void anim_start_blended_pal(char *,int,int,int);
extern void moby_set_state(char *,int,int);
extern int math_random_int_below(int);
extern void moby_aim_at_target_offset_pal(char *,void *);
extern int moby_l01_turn_toward_target_pal(char *,void *);
extern int moby_turn_toward_target_and_step_pal(char *,void *,float);
extern int coll_check_move_to_point_pal(char *,void *);
extern int moby_step_at_own_position_factor_pal(char *,float);
extern int moby_dispatch_action_by_kind(char *,void *);
extern void FastMemSet(void *,int,int);
extern void AttachManipulator(char *,int,void *);
extern void vec_random_direction(void *,float,float);
extern void part_spawn_masked_debris_pal(char *,int,void *,float,float,float,float,int);
extern void moby_set_controller_speed_limits(char *,float,float,float,float);
extern float moby_get_anim_value(char *);
extern int moby_call_helper_with_blocks_pal(char *);
extern int moby_step_at_own_position_pal(char *);
extern float math_random_float_range(float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void mat_get_euler_angles(void *,void *);
extern int hero_set_control_motion_and_step(char *,void *);
extern void FastVecScale(void *,void *,float);
extern void moby_rotate_about_point(char *,void *,float,float,float);
extern void euler_rotation_basis(void *,void *);

/* Per-frame update of the Joba security robot: picks its target (held item or hero), turns and
   walks toward it per state, starts attacks, and handles the death launch (PAL: 50 Hz timings). */
void security_robot_update_pal(Moby *self)
{
    float target[4], temp[4], matrix[16];
    SecurityRobotPalVars *state;
    char *point, *p;
    float angle, difference, distance, time, old, turn;
    int flags = 0, i;
    state=self->pvars;
    if (self->state==1) return;
    if (state->active && !g_hero_l11_input_blocked &&
        self->state!=18 && self->state!=17) return;
    turret_enemy_update_pal(self);
    if (self->state==1) return;
    if (state->unk_366==0) {
        unsigned char phase;
        *(int *)&state->partner=0;
        phase=self->behavior;
        if (phase!=0 && phase!=2 && phase!=1 && phase!=7 && phase!=8) security_robot_play_idle_pal(self);
    }
    if (state->partner) *(Quadword *)target=*(Quadword *)(((char *)state->partner)+0x10);
    else *(Quadword *)target=*(Quadword *)&g_hero.motion;
    if (state->active) {
        FastVecSub(temp,target,self->position);
        point=self->position;
        angle=0.0f;
        difference=vec_get_heading_angle(self,temp,state->unk_2F0);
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
    case 2:
        if (flag_set_second_pending(self)) {
            p=arena_get_center_point((int)self->parent);
            if (self->next_seq!=3) anim_start_blended_pal(self,3,0,8);
            self->unk_BC=0;
            security_robot_pick_wander_point(self,p);
            self->state_time=10000;
        }
        if (self->unk_BC==1 && self->state_time>250) {
            int choice=math_random_int_below(2);
            switch(choice) {
            case 0: if (self->next_seq!=1) anim_start_blended_pal(self,1,0,8); break;
            case 1: if (self->next_seq!=0) anim_start_blended_pal(self,0,0,8); break;
            }
            self->state_time=math_random_int_below(83);
        }
        if (state->unk_366) moby_start_anim_fast_pal(self);
        if (self->unk_BC==0) {
            p=(char *)state+0x330;
            if (vec_distance_squared_xy(point,p)<4.0f) self->unk_BC=1;
            if (state->active) moby_aim_at_target_offset_pal(self,p);
            else moby_l01_turn_toward_target_pal(self,p);
        } else {
            if (state->active) moby_aim_at_target_offset_pal(self,point);
            else moby_l01_turn_toward_target_pal(self,point);
        }
        break;
    case 5:
        if (self->anim_flags&MOBY_ANIM_ENDED) moby_start_anim_slow_pal(self);
        break;
    case 3:
        if (state->active) moby_aim_at_target_offset_pal(self,target);
        else if (!AimAtGroupEntityInCone_pal(self)) {
            switch(self->seq) {
            case 2: moby_l01_turn_toward_target_pal(self,target); break;
            case 3: moby_turn_toward_target_and_step_pal(self,target,state->unk_358); break;
            }
        }
        break;
    case 4:
        if (distance>14.0f) moby_start_anim_fast_pal(self);
        else if (!security_robot_try_start_attack_pal(self)) {
            if (distance<4.0f && difference<0.2617994248867035f) moby_set_state(self,11,-1);
            else if (self->state==11 && distance>5.0f) moby_set_state(self,10,-1);
        }
        break;
    case 6:
        if (state->active) coll_check_move_to_point_pal(self,target);
        else moby_step_at_own_position_factor_pal(self,angle);
        break;
    case 7:
        flags=moby_dispatch_action_by_kind(self,(char *)state+0x50);
        if (state->health<=1.0f && state->unk_354) {
            *(Quadword *)temp=*(Quadword *)(((char *)state->unk_354)+0x10);
            security_robot_destroy_held_item_pal(self,temp);
        }
        if (state->health<=0.0f && !state->unk_2B1) {
            FastMemSet((char *)state+0x2B0,0,0x40);
            AttachManipulator(self,3,(char *)state+0x2B0);
            state->unk_2B2=1;
            state->unk_2D8=0.0001f;
            state->unk_2D4=0.0001f;
            state->unk_2D0=0.0001f;
            vec_random_direction(temp,0.020000001f,0.060000002f);
            part_spawn_masked_debris_pal(self,0x20,temp,3.0f,6.0f,3.0f,6.0f,255);
            if (state->active && !math_random_int_below(2)) {
                moby_set_state(self,18,8);
                return;
            }
        }

        if ((flags&1) || (state->health<=0.0f && self->state_time>50)) {
            self->collision=0;
            moby_set_anim_type_three_pal(self,0,-1);
            part_queue_moby_for_glow(self,0,security_robot_deactivate);
        }
        break;
    }
    switch (self->state) {
    case 3:
        if (flag_set_first_pending(self)) {
            self->unk_BC=0;
            if (self->next_seq!=0) anim_start_blended_pal(self,0,0,0);
            self->state_time=0;
        }
        if (self->unk_BC==0) {
            if (state->mode<self->state_time) {
                if (self->next_seq!=3) anim_start_blended_pal(self,3,0,8);
                self->unk_BC=1;
                break;
            }
        }
        if (self->unk_BC==1) {
            if (arena_is_point_in_polygon((int)self->parent,point)) moby_set_state(self,4,2);
            moby_l01_turn_toward_target_pal(self,arena_get_center_point((int)self->parent));
        }
        break;
    case 7:
        if (flag_set_first_pending(self)) self->state_time=0;
        if (distance<4.0f || self->state_time>375 || state->unk_180>=26) moby_start_anim_fast_pal(self);
        break;
    case 6:
        if (distance>14.0f) {
            moby_set_controller_speed_limits(self,0.008f,0.124000005f,0.005026549f,0.5026549f);
            moby_set_state(self,7,3);
            if (self->next_seq!=3) anim_start_blended_pal(self,3,0,8);
        } else if (distance<4.0f || state->unk_180>=26) moby_start_anim_slow_pal(self);
        break;
    case 10:
        time=moby_get_anim_value(self);
        turn=vec_normalized_direction_dot(self,target);
        if (turn>0.01f) {
            moby_set_state(self,9,-1);
            if (self->next_seq!=5) anim_start_blended_pal(self,5,0,8);
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        } else if (turn< -0.01f) {
            moby_set_state(self,8,-1);
            if (self->next_seq!=4) anim_start_blended_pal(self,4,0,8);
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        } else if (distance<4.0f) {moby_set_state(self,11,-1);}
        else if (time<2.0f) {
            moby_set_controller_speed_limits(self,0.008f,0.040000003f,0.005026549f,0.5026549f);
            if (state->active) moby_aim_at_target_offset_pal(self,target);
            else moby_l01_turn_toward_target_pal(self,target);
        } else if (time>10.0f && moby_get_anim_value(self)<17.0f) {
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        } else if (time<20.0f) {
            if (state->active) moby_aim_at_target_offset_pal(self,target);
            else moby_l01_turn_toward_target_pal(self,target);
        } else {
            if (state->active) coll_check_move_to_point_pal(self,target);
            else moby_step_at_own_position_factor_pal(self,angle);
        }
        break;
    case 8:
        if (vec_normalized_direction_dot(self,target)> -0.01f) {
            moby_set_state(self,10,-1);
            if (self->next_seq!=6) anim_start_blended_pal(self,6,0,8);
            if (state->active) moby_call_helper_with_blocks_pal(self);else moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self)>5.0f) {
            old=state->unk_130;state->unk_130=0.01745329424738884f;
            if (state->active) coll_check_move_to_point_pal(self,target);else moby_step_at_own_position_factor_pal(self,angle);
            state->unk_130=old;
        }
        break;
    case 9:
        if (vec_normalized_direction_dot(self,target)<0.01f) {
            moby_set_state(self,10,-1);
            if (self->next_seq!=6) anim_start_blended_pal(self,6,0,8);
            if (state->active) moby_call_helper_with_blocks_pal(self);else moby_step_at_own_position_pal(self);
        } else if (moby_get_anim_value(self)>5.0f) {
            old=state->unk_130;state->unk_130=0.01745329424738884f;
            if (state->active) coll_check_move_to_point_pal(self,target);else moby_step_at_own_position_factor_pal(self,angle);
            state->unk_130=old;
        }
        break;
    case 11:
        if (flag_set_first_pending(self) && self->next_seq!=1) anim_start_blended_pal(self,1,0,8);
        if (state->active) coll_check_move_to_point_pal(self,target);else moby_step_at_own_position_factor_pal(self,angle);
    case 15: case 16:
        if (flags&2) security_robot_play_idle_pal(self);
        break;
    case 13: case 14:
        if (self->anim_flags&MOBY_ANIM_ENDED) {
            state->unk_368=0;
            if (g_hero.damage_source_moby==self) {
                moby_set_state(self,12,5);
                if (self->next_seq!=7) anim_start_blended_pal(self,7,0,8);
            } else security_robot_play_idle_pal(self);
        }
        security_robot_damage_along_arm_swing(self);
        break;
    case 18:
        if (flag_set_first_pending(self)) {
            FastVecSub(state->motion,arena_get_center_point((int)self->parent),point);
            state->motion[2]=0;
            vec_scale_to_length(state->motion,state->motion,math_random_float_range(3.0f,5.0f)*0.020000001f);
            state->active=0;
            for(i=0;i<3;i++) {
                float *spin=state->unk_340;
                spin[i]=math_random_float_range(240.0f,720.0f)*0.0003490659f;
                qcopy_nc((char *)matrix+i*16,(char *)self+0xC0+i*16);
            }
            mat_get_euler_angles(matrix,self->rot);
            if (self->next_seq!=13) anim_start_blended_pal(self,13,0,25);
            self->flags&=~MOBY_IS_TARGET;
        }
        { float gravity=state->gravity;
          state->motion[2]=state->motion[2]-gravity; }
        hero_set_control_motion_and_step(self,state->motion);
        FastVecScale(state->unk_340,state->unk_340,0.98f);
        *(Quadword *)matrix=0;
        matrix[2]=state->unk_30;
        *(Quadword *)temp=*(Quadword *)matrix;
        moby_rotate_about_point(self,temp,state->unk_340[0],state->unk_340[1],state->unk_340[2]);
        euler_rotation_basis(self->rot_rows,self->rot);
        p=arena_get_center_point((int)self->parent);
        if (self->position[2]<*(float *)(p+8)+5.0f || !math_random_int_below(450) || self->state_time>300) {
            self->collision=0;
            moby_set_anim_type_three_pal(self,0,-1);
            part_queue_moby_for_glow(self,0,security_robot_deactivate);
        }
        break;
    }
    security_robot_finish_frame(self);
}
