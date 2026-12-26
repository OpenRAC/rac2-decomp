#include "common.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quad __attribute__((mode(TI)));
extern int g_hero_l11_input_blocked __attribute__((sda));
extern char *g_hit_l11_result NOT_SDA;
extern void flying_enemy_hit_and_init(char *),enemy_count_frames_draw_glow(char *),enemy_reset_to_idle(char *);
extern void enemy_pick_random_home_spot(char *,char *);
extern int enemy_aim_at_group_entity_in_cone_short(char *,void *);
extern char *arena_get_center_point(char *);
extern int arena_is_point_in_polygon(char *,void *);
extern void moby_set_anim_type_three(char *,int,int);
extern void moby_set_state(void *,int,int),anim_start_blended(void *,int,int,int);
extern int math_random_int_below(int),flag_set_second_pending(void *),flag_set_first_pending(void *),moby_dispatch_action_by_kind(void *,void *);
extern float vec_get_heading_angle(void *,void *,void *),fast_arc_tan(float,float),FastDiffRots(float,float),fast_vec_dist(void *,void *),vec_distance_xy(void *,void *),moby_get_anim_value(void *),math_random_float_range(float,float);
extern void FastVecSub(void *,void *,void *),FastVecAdd(void *,void *,void *),vec_scale_to_length(void *,void *,float),FastVecScale(void *,void *,float),euler_rotation_basis(void *,void *),mat_get_euler_angles(void *,void *);
extern void moby_set_controller_speed_limits(void *,float,float,float,float), moby_rotate_about_point(void *,void *,float,float,float);
extern int moby_aim_at_target_offset(void *,void *);
extern int moby_l01_turn_toward_target(void *,void *);
extern int moby_step_at_own_position_factor(void *,float);
extern int moby_turn_toward_target_and_step(void *,void *,float);
extern int hero_set_control_motion_and_step(void *,void *);
extern int moby_step_controller(void *,void *,float);
extern int coll_test_point(void *,int,void *,float);
extern int coll_test_hit_at_bone(void *,int,int,int,int,int,float,float,float);
/* Starts an animation with the given blend, unless the moby is already playing it. */
static __inline__ void SetAnimation(Moby *moby, int animation, int mode, int blend)
{
    if (moby->next_seq != animation) anim_start_blended(moby, animation, mode, blend);
}
/* Flies to one point from afar and another up close; case 7 uses one point for both. */
static __inline__ void FlyByDistance(char *moby, float *farPoint, float *nearPoint, float distance)
{
    if (distance>3.0f) moby_aim_at_target_offset(moby,farPoint);
    else moby_aim_at_target_offset(moby,nearPoint);
}
/* Runs the flying enemy: it hovers, chases and attacks the hero, and plays the matching animations in each state. */
void flying_l11_enemy_update(Moby *moby)
{
    float target_pos[4],delta[4],zero[4],matrix[4][4];
    char *pvars=moby->pvars, *arena_center;
    float target_heading,heading_error,distance;
    int i,action_flags,path_clear;
    float *spin;
    if (moby->state==1) return;
    if (((JobaEnemy3Vars *)pvars)->unk_286 && !g_hero_l11_input_blocked && moby->state!=11 && moby->state!=10) return;
    flying_enemy_hit_and_init(moby);
    if (moby->state==1) return;
    if (((JobaEnemy3Vars *)pvars)->unk_286 && !g_hero_l11_input_blocked) return;
    if (!((JobaEnemy3Vars *)pvars)->unk_282) {
        ((JobaEnemy3Vars *)pvars)->unk_270=0;
        if (moby->behavior==3) {
            moby_set_state(moby,5,2);
            if (math_random_int_below(2)) {
                SetAnimation(moby,1,0,10);
            } else SetAnimation(moby,4,0,10);
        }
    }
    arena_center=0;
    if ((char *)moby->parent) arena_center=arena_get_center_point((char *)moby->parent);
    if (((JobaEnemy3Vars *)pvars)->unk_270) (*(Quad *)(target_pos)=*(Quad *)((char *)((JobaEnemy3Vars *)pvars)->unk_270+0x10)); else (*(Quad *)(target_pos)=*(Quad *)(&g_hero.motion));
    if (((JobaEnemy3Vars *)pvars)->unk_286) {
        FastVecSub(delta,target_pos,moby->position);
        target_heading=0;
        heading_error=vec_get_heading_angle(moby,delta,((JobaEnemy3Vars *)pvars)->unk_210);
    } else {
        target_heading=fast_arc_tan(target_pos[0]-moby->position[0],target_pos[1]-moby->position[1]);
        heading_error=FastDiffRots(target_heading,moby->rot[2]);
    }
    distance=fast_vec_dist(moby->position,target_pos);
    if (moby->behavior==2) {
        if (flag_set_second_pending(moby)) {
            SetAnimation(moby,6,0,10);
            moby->unk_BC=0;
            moby_set_controller_speed_limits(moby,0.00444444455f,0.1333333403f,0.006981317885f,0.2094395459f);
            enemy_pick_random_home_spot(moby,arena_center);
            moby->state_time=10000;
        }
        if (moby->unk_BC==1 && moby->state_time>=301) {
            switch (math_random_int_below(2)) {
            case 0:
                SetAnimation(moby,1,0,10);
                break;
            case 1:
                SetAnimation(moby,4,0,10);
                break;
            }
            moby->state_time=math_random_int_below(100);
        }
        if (((JobaEnemy3Vars *)pvars)->unk_282) {
            moby_set_state(moby,6,3);
            SetAnimation(moby,2,0,10);
        }
        {
            char *home=(char *)((JobaEnemy3Vars *)pvars)->unk_250;
            if (!moby->unk_BC && vec_distance_xy(moby->position,home)<0.5f) moby->unk_BC=1;
            else if (((JobaEnemy3Vars *)pvars)->unk_286) moby_aim_at_target_offset(moby,home);
            else moby_l01_turn_toward_target(moby,home);
        }
    }
    switch (moby->state) {
    case 3:
        if (flag_set_first_pending(moby)) {
            moby->unk_BC=0;
            SetAnimation(moby,1,0,0);
            moby->state_time=0;
        }
        if (!moby->unk_BC && ((JobaEnemy3Vars *)pvars)->unk_284<moby->state_time) {
            SetAnimation(moby,6,0,10);
            moby->unk_BC=1;
        } else if (moby->unk_BC==1) {
            if (arena_is_point_in_polygon((char *)moby->parent,moby->position)) moby_set_state(moby,5,2);
            moby_l01_turn_toward_target(moby,arena_get_center_point((char *)moby->parent));
        }
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            SetAnimation(moby,6,0,10);
            moby->state_time=0;
        }
        vec_scale_to_length(zero,moby->rot_rows[2],((JobaEnemy3Vars *)pvars)->move.clearance+((JobaEnemy3Vars *)pvars)->move.radius);
        FastVecAdd(delta,moby->position,zero);
        path_clear=1;
        if (coll_test_point(delta,5,moby,((JobaEnemy3Vars *)pvars)->move.radius) && g_hit_l11_result && *(short *)((u8 *)g_hit_l11_result + 0xAA)==MOBY_CLASS_ARACHNOID) path_clear=0;
        if (path_clear) {
            moby->collision=*(int *)((u8 *)(char *)moby->pclass + 0x10);
            moby_set_state(moby,5,2);
        }
        moby->position[2]+=0.1333333403f;
        break;
    case 5: break;
    case 6:
        if (moby->anim_flags&2) moby_set_state(moby,7,-1);
        break;
    case 7:
        if (flag_set_first_pending(moby)) SetAnimation(moby,6,0,15);
        if (moby->seq==5 && distance>14.0f) {
            SetAnimation(moby,6,0,4);
            moby_set_controller_speed_limits(moby,0.00444444455f,0.1333333403f,0.006981317885f,0.2094395459f);
        } else if (moby->seq==6 && distance<9.0f) {
            SetAnimation(moby,5,0,4);
            moby_set_controller_speed_limits(moby,0.002222222276f,0.06666667014f,0.006981317885f,0.2094395459f);
        }
        if (((JobaEnemy3Vars *)pvars)->unk_286) {
            if (distance<3.0f && heading_error<0.01745329425f) {
                moby_set_state(moby,9,-1);
                SetAnimation(moby,3,4,3);
            } else FlyByDistance(moby,target_pos,target_pos,distance);
        } else {
            if (distance<3.0f && heading_error<0.01745329425f) {
                moby_set_state(moby,9,-1);
                SetAnimation(moby,3,4,3);
            } else if (distance>3.0f) {
                if (!enemy_aim_at_group_entity_in_cone_short(moby,moby->position)) moby_turn_toward_target_and_step(moby,target_pos,((JobaEnemy3Vars *)pvars)->angle);
            } else moby_step_controller(moby,moby->position,target_heading);
        }
        break;
    case 8:
        if (flag_set_first_pending(moby)) moby_set_controller_speed_limits(moby,0.1388888955f,1.666666746f,0.00349065894f,0.1047197729f);
        if (moby->seq==7) {
            if (moby_get_anim_value(moby)<=14.0f) {
                if (((JobaEnemy3Vars *)pvars)->unk_286) moby_aim_at_target_offset(moby,target_pos);
                else moby_step_controller(moby,target_pos,target_heading);
                coll_test_hit_at_bone(moby,0,1,0,1,0,0.4f,((JobaEnemy3Vars *)pvars)->info.damage,1.0f);
            } else {
                moby_set_controller_speed_limits(moby,0.05555555597f,0.03333333507f,0.00349065894f,0.1047197729f);
                vec_scale_to_length(delta,moby->rot_rows,-4.0f);
                FastVecAdd(delta,moby->position,delta);
                ((JobaEnemy3Vars *)pvars)->move.flags|=0x10;
                if (((JobaEnemy3Vars *)pvars)->unk_286) moby_aim_at_target_offset(moby,delta); else moby_l01_turn_toward_target(moby,delta);
                ((JobaEnemy3Vars *)pvars)->move.flags&=~0x10;
                coll_test_hit_at_bone(moby,0,1,0,1,0,0.4f,((JobaEnemy3Vars *)pvars)->info.damage,1.0f);
            }
        }
        if (moby->anim_flags&2) {
            if (g_hero.damage_source_moby==moby) {
                SetAnimation(moby,2,0,10);
                moby_set_state(moby,6,-1);
            } else moby_set_state(moby,7,-1);
        }
        break;
    case 9:
        if (!((JobaEnemy3Vars *)pvars)->unk_286) moby_step_at_own_position_factor(moby,target_heading);
        if (moby->anim_flags&2) {
            SetAnimation(moby,7,4,3);
            moby_set_state(moby,8,-1);
        }
        break;
    case 10:
        action_flags=moby_dispatch_action_by_kind(moby,&((JobaEnemy3Vars *)pvars)->reaction.fade.timer);
        if (moby->seq==8) {
            if (!math_random_int_below(30) || (action_flags&1)) {
                if (moby_get_anim_value(moby)<10.0f && ((JobaEnemy3Vars *)pvars)->unk_286 && !math_random_int_below(2)) moby_set_state(moby,11,-1);
                else { moby_set_anim_type_three(moby,0,-1); enemy_reset_to_idle(moby); }
            }
        } else if (action_flags&2) {
            SetAnimation(moby,2,0,10);
            moby_set_state(moby,6,3);
        }
        break;
    case 11:
        if (flag_set_first_pending(moby)) {
            FastVecSub(((JobaEnemy3Vars *)pvars)->move.velocity,arena_get_center_point((char *)moby->parent),moby->position);
            ((JobaEnemy3Vars *)pvars)->move.velocity[2]=0;
            vec_scale_to_length(((JobaEnemy3Vars *)pvars)->move.velocity,((JobaEnemy3Vars *)pvars)->move.velocity,math_random_float_range(3.0f,5.0f)*0.0166666675f);
            ((JobaEnemy3Vars *)pvars)->unk_286=0;
            spin=(float *)((JobaEnemy3Vars *)pvars)->unk_260;
            for (i=0;i<3;i++) {
                spin[i]=math_random_float_range(240.0f,720.0f)*0.0002908882452175021f;
                qcopy(matrix[i],((char *)moby->rot_rows)+i*16);
            }
            mat_get_euler_angles(matrix,moby->rot);
            SetAnimation(moby,9,0,30);
            moby->flags&=0xEFFF;
        }
        ((JobaEnemy3Vars *)pvars)->move.velocity[2]-=((JobaEnemy3Vars *)pvars)->move.gravity;
        hero_set_control_motion_and_step(moby,((JobaEnemy3Vars *)pvars)->move.velocity);
        FastVecScale(((JobaEnemy3Vars *)pvars)->unk_260,((JobaEnemy3Vars *)pvars)->unk_260,0.98f);
        *(Quad *)zero=0;
        zero[2]=((JobaEnemy3Vars *)pvars)->info.aim_height;
        (*(Quad *)(delta)=*(Quad *)(zero));
        moby_rotate_about_point(moby,delta,((JobaEnemy3Vars *)pvars)->unk_260[0],((JobaEnemy3Vars *)pvars)->unk_260[1],((JobaEnemy3Vars *)pvars)->unk_260[2]);
        euler_rotation_basis(moby->rot_rows,moby->rot);
        if (moby->position[2]<*(float *)((u8 *)(arena_get_center_point((char *)moby->parent)) + 8)+5.0f || !math_random_int_below(450) || moby->state_time>=301) {
            moby_set_anim_type_three(moby,0,-1);
            enemy_reset_to_idle(moby);
        }
        break;
    }
    enemy_count_frames_draw_glow(moby);
}
