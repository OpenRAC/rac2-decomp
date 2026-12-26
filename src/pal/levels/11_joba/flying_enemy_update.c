#include "include_asm.h"

#include "common.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quad __attribute__((mode(TI)));
extern int g_hero_l11_input_blocked __attribute__((sda));
extern char *g_hit_l11_result NOT_SDA;
extern void flying_enemy_hit_and_init_pal(char *),enemy_count_frames_draw_glow(char *),enemy_reset_to_idle_pal(char *);
extern void enemy_pick_random_home_spot(char *,char *);
extern int enemy_aim_at_group_entity_in_cone_short_pal(char *,void *);
extern char *arena_get_center_point(char *);
extern int arena_is_point_in_polygon(char *,void *);
extern void moby_set_anim_type_three_pal(char *,int,int);
extern void moby_set_state(void *,int,int),anim_start_blended_pal(void *,int,int,int);
extern int math_random_int_below(int),flag_set_second_pending(void *),flag_set_first_pending(void *),moby_dispatch_action_by_kind(void *,void *);
extern float vec_get_heading_angle(void *,void *,void *),fast_arc_tan(float,float),FastDiffRots(float,float),fast_vec_dist(void *,void *),vec_distance_xy(void *,void *),moby_get_anim_value(void *),math_random_float_range(float,float);
extern void FastVecSub(void *,void *,void *),FastVecAdd(void *,void *,void *),vec_scale_to_length(void *,void *,float),FastVecScale(void *,void *,float),euler_rotation_basis(void *,void *),mat_get_euler_angles(void *,void *);
extern void moby_set_controller_speed_limits(void *,float,float,float,float), moby_aim_at_target_offset_pal(void *,void *), moby_rotate_about_point(void *,void *,float,float,float);
extern int moby_l01_turn_toward_target_pal(void *,void *);
extern int moby_step_at_own_position_factor_pal(void *,float);
extern int moby_turn_toward_target_and_step_pal(void *,void *,float);
extern int hero_set_control_motion_and_step(void *,void *);
extern int moby_step_controller_pal(void *,void *,float);
extern int coll_test_point(void *,int,void *,float);
extern int coll_test_hit_at_bone(void *,int,int,int,int,int,float,float,float);
static __inline__ void SetAnimation(Moby *moby, int animation, int mode, int blend)
{
    if (moby->next_seq != animation) anim_start_blended_pal(moby, animation, mode, blend);
}
/* Flies to one point from afar and another up close; case 7 uses one point for both. */
static __inline__ void FlyByDistance(char *moby, float *far_point, float *near_point, float distance)
{
    if (distance>3.0f) moby_aim_at_target_offset_pal(moby,far_point);
    else moby_aim_at_target_offset_pal(moby,near_point);
}

/* Per-frame update of the flying enemy in the L11 arena: picks the hero or a target as its goal,
   handles hit reactions, then runs its state machine (patrol, charge, attack, hurt, tumble)
   (PAL: 50 Hz timings). */
void flying_l11_enemy_update_pal(Moby *moby)
{
    float target[4],delta[4],zero[4],matrix[4][4];
    char *vars=moby->pvars, *node;
    float angle,turn,distance;
    int i,flags,clear;
    float *spin;
    if (moby->state==1) return;
    if (((JobaEnemy3Vars *)vars)->unk_286 && !g_hero_l11_input_blocked && moby->state!=11 && moby->state!=10) return;
    flying_enemy_hit_and_init_pal(moby);
    if (moby->state==1) return;
    if (((JobaEnemy3Vars *)vars)->unk_286 && !g_hero_l11_input_blocked) return;
    if (!((JobaEnemy3Vars *)vars)->unk_282) {
        ((JobaEnemy3Vars *)vars)->unk_270=0;
        if (moby->behavior==3) {
            moby_set_state(moby,5,2);
            if (math_random_int_below(2)) {
                SetAnimation(moby,1,0,8);
            } else SetAnimation(moby,4,0,8);
        }
    }
    node=0;
    if ((char *)moby->parent) node=arena_get_center_point((char *)moby->parent);
    if (((JobaEnemy3Vars *)vars)->unk_270) (*(Quad *)(target)=*(Quad *)((char *)((JobaEnemy3Vars *)vars)->unk_270+0x10)); else (*(Quad *)(target)=*(Quad *)(&g_hero.motion));
    if (((JobaEnemy3Vars *)vars)->unk_286) {
        FastVecSub(delta,target,moby->position);
        angle=0;
        turn=vec_get_heading_angle(moby,delta,((JobaEnemy3Vars *)vars)->unk_210);
    } else {
        angle=fast_arc_tan(target[0]-moby->position[0],target[1]-moby->position[1]);
        turn=FastDiffRots(angle,moby->rot[2]);
    }
    distance=fast_vec_dist(moby->position,target);
    if (moby->behavior==2) {
        if (flag_set_second_pending(moby)) {
            SetAnimation(moby,6,0,8);
            moby->unk_BC=0;
            moby_set_controller_speed_limits(moby,0.0064000003f,0.16000001f,0.010053098f,0.25132746f);
            enemy_pick_random_home_spot(moby,node);
            moby->state_time=10000;
        }
        if (moby->unk_BC==1 && moby->state_time>=251) {
            switch (math_random_int_below(2)) {
            case 0:
                SetAnimation(moby,1,0,8);
                break;
            case 1:
                SetAnimation(moby,4,0,8);
                break;
            }
            moby->state_time=math_random_int_below(83);
        }
        if (((JobaEnemy3Vars *)vars)->unk_282) {
            moby_set_state(moby,6,3);
            SetAnimation(moby,2,0,8);
        }
        {
            char *home=(char *)((JobaEnemy3Vars *)vars)->unk_250;
            if (!moby->unk_BC && vec_distance_xy(moby->position,home)<0.5f) moby->unk_BC=1;
            else if (((JobaEnemy3Vars *)vars)->unk_286) moby_aim_at_target_offset_pal(moby,home);
            else moby_l01_turn_toward_target_pal(moby,home);
        }
    }
    switch (moby->state) {
    case 3:
        if (flag_set_first_pending(moby)) {
            moby->unk_BC=0;
            SetAnimation(moby,1,0,0);
            moby->state_time=0;
        }
        if (!moby->unk_BC && ((JobaEnemy3Vars *)vars)->unk_284<moby->state_time) {
            SetAnimation(moby,6,0,8);
            moby->unk_BC=1;
        } else if (moby->unk_BC==1) {
            if (arena_is_point_in_polygon((char *)moby->parent,moby->position)) moby_set_state(moby,5,2);
            moby_l01_turn_toward_target_pal(moby,arena_get_center_point((char *)moby->parent));
        }
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            SetAnimation(moby,6,0,8);
            moby->state_time=0;
        }
        vec_scale_to_length(zero,moby->rot_rows[2],((JobaEnemy3Vars *)vars)->move.clearance+((JobaEnemy3Vars *)vars)->move.radius);
        FastVecAdd(delta,moby->position,zero);
        clear=1;
        if (coll_test_point(delta,5,moby,((JobaEnemy3Vars *)vars)->move.radius) && g_hit_l11_result && *(short *)((u8 *)g_hit_l11_result + 0xAA)==MOBY_CLASS_ARACHNOID) clear=0;
        if (clear) {
            moby->collision=*(int *)((u8 *)(char *)moby->pclass + 0x10);
            moby_set_state(moby,5,2);
        }
        moby->position[2]+=0.16000001f;
        break;
    case 5: break;
    case 6:
        if (moby->anim_flags&2) moby_set_state(moby,7,-1);
        break;
    case 7:
        if (flag_set_first_pending(moby)) SetAnimation(moby,6,0,12);
        if (moby->seq==5 && distance>14.0f) {
            SetAnimation(moby,6,0,3);
            moby_set_controller_speed_limits(moby,0.0064000003f,0.16000001f,0.010053098f,0.25132746f);
        } else if (moby->seq==6 && distance<9.0f) {
            SetAnimation(moby,5,0,3);
            moby_set_controller_speed_limits(moby,0.0032000002f,0.080000006f,0.010053098f,0.25132746f);
        }
        if (((JobaEnemy3Vars *)vars)->unk_286) {
            if (distance<3.0f && turn<0.01745329425f) {
                moby_set_state(moby,9,-1);
                SetAnimation(moby,3,4,2);
            } else FlyByDistance(moby,target,target,distance);
        } else {
            if (distance<3.0f && turn<0.01745329425f) {
                moby_set_state(moby,9,-1);
                SetAnimation(moby,3,4,2);
            } else if (distance>3.0f) {
                if (!enemy_aim_at_group_entity_in_cone_short_pal(moby,moby->position)) moby_turn_toward_target_and_step_pal(moby,target,((JobaEnemy3Vars *)vars)->angle);
            } else moby_step_controller_pal(moby,moby->position,angle);
        }
        break;
    case 8:
        if (flag_set_first_pending(moby)) moby_set_controller_speed_limits(moby,0.2f,2.0000002f,0.005026549f,0.12566373f);
        if (moby->seq==7) {
            if (moby_get_anim_value(moby)<=14.0f) {
                if (((JobaEnemy3Vars *)vars)->unk_286) moby_aim_at_target_offset_pal(moby,target);
                else moby_step_controller_pal(moby,target,angle);
                coll_test_hit_at_bone(moby,0,1,0,1,0,0.4f,((JobaEnemy3Vars *)vars)->info.damage,1.0f);
            } else {
                moby_set_controller_speed_limits(moby,0.080000006f,0.040000003f,0.005026549f,0.12566373f);
                vec_scale_to_length(delta,moby->rot_rows,-4.0f);
                FastVecAdd(delta,moby->position,delta);
                ((JobaEnemy3Vars *)vars)->move.flags|=0x10;
                if (((JobaEnemy3Vars *)vars)->unk_286) moby_aim_at_target_offset_pal(moby,delta); else moby_l01_turn_toward_target_pal(moby,delta);
                ((JobaEnemy3Vars *)vars)->move.flags&=~0x10;
                coll_test_hit_at_bone(moby,0,1,0,1,0,0.4f,((JobaEnemy3Vars *)vars)->info.damage,1.0f);
            }
        }
        if (moby->anim_flags&2) {
            if (g_hero.damage_source_moby==moby) {
                SetAnimation(moby,2,0,8);
                moby_set_state(moby,6,-1);
            } else moby_set_state(moby,7,-1);
        }
        break;
    case 9:
        if (!((JobaEnemy3Vars *)vars)->unk_286) moby_step_at_own_position_factor_pal(moby,angle);
        if (moby->anim_flags&2) {
            SetAnimation(moby,7,4,2);
            moby_set_state(moby,8,-1);
        }
        break;
    case 10:
        flags=moby_dispatch_action_by_kind(moby,&((JobaEnemy3Vars *)vars)->reaction.fade.timer);
        if (moby->seq==8) {
            if (!math_random_int_below(30) || (flags&1)) {
                if (moby_get_anim_value(moby)<10.0f && ((JobaEnemy3Vars *)vars)->unk_286 && !math_random_int_below(2)) moby_set_state(moby,11,-1);
                else { moby_set_anim_type_three_pal(moby,0,-1); enemy_reset_to_idle_pal(moby); }
            }
        } else if (flags&2) {
            SetAnimation(moby,2,0,8);
            moby_set_state(moby,6,3);
        }
        break;
    case 11:
        if (flag_set_first_pending(moby)) {
            FastVecSub(((JobaEnemy3Vars *)vars)->move.velocity,arena_get_center_point((char *)moby->parent),moby->position);
            ((JobaEnemy3Vars *)vars)->move.velocity[2]=0;
            vec_scale_to_length(((JobaEnemy3Vars *)vars)->move.velocity,((JobaEnemy3Vars *)vars)->move.velocity,math_random_float_range(3.0f,5.0f)*0.020000001f);
            ((JobaEnemy3Vars *)vars)->unk_286=0;
            spin=(float *)((JobaEnemy3Vars *)vars)->unk_260;
            for (i=0;i<3;i++) {
                spin[i]=math_random_float_range(240.0f,720.0f)*0.0003490659f;
                qcopy(matrix[i],((char *)moby->rot_rows)+i*16);
            }
            mat_get_euler_angles(matrix,moby->rot);
            SetAnimation(moby,9,0,25);
            moby->flags&=0xEFFF;
        }
        ((JobaEnemy3Vars *)vars)->move.velocity[2]-=((JobaEnemy3Vars *)vars)->move.gravity;
        hero_set_control_motion_and_step(moby,((JobaEnemy3Vars *)vars)->move.velocity);
        FastVecScale(((JobaEnemy3Vars *)vars)->unk_260,((JobaEnemy3Vars *)vars)->unk_260,0.98f);
        *(Quad *)zero=0;
        zero[2]=((JobaEnemy3Vars *)vars)->info.aim_height;
        (*(Quad *)(delta)=*(Quad *)(zero));
        moby_rotate_about_point(moby,delta,((JobaEnemy3Vars *)vars)->unk_260[0],((JobaEnemy3Vars *)vars)->unk_260[1],((JobaEnemy3Vars *)vars)->unk_260[2]);
        euler_rotation_basis(moby->rot_rows,moby->rot);
        if (moby->position[2]<*(float *)((u8 *)(arena_get_center_point((char *)moby->parent)) + 8)+5.0f || !math_random_int_below(450) || moby->state_time>=301) {
            moby_set_anim_type_three_pal(moby,0,-1);
            enemy_reset_to_idle_pal(moby);
        }
        break;
    }
    enemy_count_frames_draw_glow(moby);
}
