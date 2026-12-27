#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/moby.h"

#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
extern int g_hollow_world_l11 __attribute__((sda));
extern CollisionHit g_collision_hit_l11 NOT_SDA;
extern void flying_enemy_hit_and_init_pal(char *),enemy_count_frames_draw_glow(char *),enemy_reset_to_idle_pal(char *);
extern void enemy_pick_random_home_spot(char *,char *);
extern int enemy_aim_at_group_entity_in_cone_short_pal(char *,void *);
extern char *arena_get_center_point(char *);
extern int arena_is_point_in_polygon(char *,void *);
extern void moby_set_anim_type_three_pal(char *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_aim_at_target_offset_pal(void *,void *);
extern int moby_turn_toward_target_l01_pal(void *,void *);
extern int moby_step_at_own_position_factor_pal(void *,float);
extern int moby_turn_toward_target_and_step_pal(void *,void *,float);
extern int moby_step_controller_pal(void *,void *,float);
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
void flying_enemy_update_l11_pal(Moby *moby)
{
    float target_pos[4],delta[4],zero[4],matrix[4][4];
    JobaEnemy3Vars *vars=moby->pvars, *arena_center;
    float target_heading,heading_error,distance;
    int i,action_flags,path_clear;
    float *spin;
    if (moby->state==1) return;
    if (vars->was_hit && !g_hollow_world_l11 && moby->state!=JOBA_FLYER_IS_THROWN_OUT && moby->state!=JOBA_FLYER_IS_HIT) return;
    flying_enemy_hit_and_init_pal(moby);
    if (moby->state==1) return;
    if (vars->was_hit && !g_hollow_world_l11) return;
    if (!vars->is_dying) {
        vars->target=0;
        if (moby->behavior==3) {
            moby_set_state(moby,JOBA_FLYER_STARTS_FIGHT,2);
            if (math_random_int_below(2)) {
                SetAnimation(moby,1,0,8);
            } else SetAnimation(moby,4,0,8);
        }
    }
    arena_center=0;
    if (moby->parent) arena_center=arena_get_center_point((char *)moby->parent);
    if (vars->target) (*(VecQuad *)target_pos=*(VecQuad *)((char *)vars->target+0x10)); else (*(VecQuad *)target_pos=*(VecQuad *)g_hero.motion.pos);
    if (vars->was_hit) {
        FastVecSub(delta,target_pos,moby->position);
        target_heading=0;
        heading_error=vec_get_heading_angle(moby,delta,vars->rot_rows);
    } else {
        target_heading=fast_arc_tan(target_pos[0]-moby->position[0],target_pos[1]-moby->position[1]);
        heading_error=FastDiffRots(target_heading,moby->rot[2]);
    }
    distance=fast_vec_dist(moby->position,target_pos);
    if (moby->behavior==2) {
        if (flag_set_second_pending(moby)) {
            SetAnimation(moby,6,0,8);
            moby->command=0;
            moby_set_controller_speed_limits(moby,PAL_ACCEL(PER_SEC_SQ(16)),PAL_SPEED(PER_SEC(8)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(720))));
            enemy_pick_random_home_spot(moby,arena_center);
            moby->state_time=10000;
        }
        if (moby->command==1 && moby->state_time>=251) {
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
        if (vars->is_dying) {
            moby_set_state(moby,JOBA_FLYER_IS_PUSHED,3);
            SetAnimation(moby,2,0,8);
        }
        {
            char *home=(char *)vars->home;
            if (!moby->command && vec_distance_xy(moby->position,home)<0.5f) moby->command=1;
            else if (vars->was_hit) moby_aim_at_target_offset_pal(moby,home);
            else moby_turn_toward_target_l01_pal(moby,home);
        }
    }
    switch (moby->state) {
    case JOBA_FLYER_STANDS:
        if (flag_set_first_pending(moby)) {
            moby->command=0;
            SetAnimation(moby,1,0,0);
            moby->state_time=0;
        }
        if (!moby->command && vars->state_frames<moby->state_time) {
            SetAnimation(moby,6,0,8);
            moby->command=1;
        } else if (moby->command==1) {
            if (arena_is_point_in_polygon((char *)moby->parent,moby->position)) moby_set_state(moby,JOBA_FLYER_STARTS_FIGHT,2);
            moby_turn_toward_target_l01_pal(moby,arena_get_center_point((char *)moby->parent));
        }
        break;
    case JOBA_FLYER_TAKES_OFF:
        if (flag_set_first_pending(moby)) {
            SetAnimation(moby,6,0,8);
            moby->state_time=0;
        }
        vec_scale_to_length(zero,moby->rot_rows[2],vars->move.clearance+vars->move.radius);
        FastVecAdd(delta,moby->position,zero);
        path_clear=1;
        if (coll_test_point(delta,5,moby,vars->move.radius) && (char *)g_collision_hit_l11.moby && g_collision_hit_l11.moby->oclass==MOBY_CLASS_ARACHNOID) path_clear=0;
        if (path_clear) {
            moby->collision=moby->pclass->collision;
            moby_set_state(moby,JOBA_FLYER_STARTS_FIGHT,2);
        }
        moby->position[2]+=PAL_SPEED(PER_SEC(8));
        break;
    case JOBA_FLYER_STARTS_FIGHT: break;
    case JOBA_FLYER_IS_PUSHED:
        if (moby->anim_flags&2) moby_set_state(moby,JOBA_FLYER_CHASES,-1);
        break;
    case JOBA_FLYER_CHASES:
        if (flag_set_first_pending(moby)) SetAnimation(moby,6,0,12);
        if (moby->seq==5 && distance>14.0f) {
            SetAnimation(moby,6,0,3);
            moby_set_controller_speed_limits(moby,PAL_ACCEL(PER_SEC_SQ(16)),PAL_SPEED(PER_SEC(8)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(720))));
        } else if (moby->seq==6 && distance<9.0f) {
            SetAnimation(moby,5,0,3);
            moby_set_controller_speed_limits(moby,PAL_ACCEL(PER_SEC_SQ(8)),PAL_SPEED(PER_SEC(4)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(720))));
        }
        if (vars->was_hit) {
            if (distance<3.0f && heading_error<DEG(1)) {
                moby_set_state(moby,JOBA_FLYER_BACKS_AWAY,-1);
                SetAnimation(moby,3,4,2);
            } else FlyByDistance(moby,target_pos,target_pos,distance);
        } else {
            if (distance<3.0f && heading_error<DEG(1)) {
                moby_set_state(moby,JOBA_FLYER_BACKS_AWAY,-1);
                SetAnimation(moby,3,4,2);
            } else if (distance>3.0f) {
                if (!enemy_aim_at_group_entity_in_cone_short_pal(moby,moby->position)) moby_turn_toward_target_and_step_pal(moby,target_pos,vars->angle);
            } else moby_step_controller_pal(moby,moby->position,target_heading);
        }
        break;
    case JOBA_FLYER_HITS:
        if (flag_set_first_pending(moby)) moby_set_controller_speed_limits(moby,0.2f,PAL_SPEED(PER_SEC(100)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(360))));
        if (moby->seq==7) {
            if (moby_get_anim_value(moby)<=14.0f) {
                if (vars->was_hit) moby_aim_at_target_offset_pal(moby,target_pos);
                else moby_step_controller_pal(moby,target_pos,target_heading);
                coll_test_hit_at_bone(moby,0,1,0,1,0,0.4f,vars->info.damage,1.0f);
            } else {
                moby_set_controller_speed_limits(moby,PAL_ACCEL(PER_SEC_SQ(200)),PAL_SPEED(PER_SEC(2)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(360))));
                vec_scale_to_length(delta,moby->rot_rows,-4.0f);
                FastVecAdd(delta,moby->position,delta);
                vars->move.flags|=0x10;
                if (vars->was_hit) moby_aim_at_target_offset_pal(moby,delta); else moby_turn_toward_target_l01_pal(moby,delta);
                vars->move.flags&=~0x10;
                coll_test_hit_at_bone(moby,0,1,0,1,0,0.4f,vars->info.damage,1.0f);
            }
        }
        if (moby->anim_flags&2) {
            if (g_hero.damage_source_moby==moby) {
                SetAnimation(moby,2,0,8);
                moby_set_state(moby,JOBA_FLYER_IS_PUSHED,-1);
            } else moby_set_state(moby,JOBA_FLYER_CHASES,-1);
        }
        break;
    case JOBA_FLYER_BACKS_AWAY:
        if (!vars->was_hit) moby_step_at_own_position_factor_pal(moby,target_heading);
        if (moby->anim_flags&2) {
            SetAnimation(moby,7,4,2);
            moby_set_state(moby,JOBA_FLYER_HITS,-1);
        }
        break;
    case JOBA_FLYER_IS_HIT:
        action_flags=moby_dispatch_action_by_kind(moby,&vars->reaction.fade.timer);
        if (moby->seq==8) {
            if (!math_random_int_below(30) || (action_flags&1)) {
                if (moby_get_anim_value(moby)<10.0f && vars->was_hit && !math_random_int_below(2)) moby_set_state(moby,JOBA_FLYER_IS_THROWN_OUT,-1);
                else { moby_set_anim_type_three_pal(moby,0,-1); enemy_reset_to_idle_pal(moby); }
            }
        } else if (action_flags&2) {
            SetAnimation(moby,2,0,8);
            moby_set_state(moby,JOBA_FLYER_IS_PUSHED,3);
        }
        break;
    case JOBA_FLYER_IS_THROWN_OUT:
        if (flag_set_first_pending(moby)) {
            FastVecSub(vars->move.velocity,arena_get_center_point((char *)moby->parent),moby->position);
            vars->move.velocity[2]=0;
            vec_scale_to_length(vars->move.velocity,vars->move.velocity,math_random_float_range(3.0f,5.0f)*PAL_SPEED(PER_SEC(1)));
            vars->was_hit=0;
            spin=(float *)vars->spin;
            for (i=0;i<3;i++) {
                spin[i]=math_random_float_range(240.0f,720.0f)*PAL_SPEED(DEG_PER_SEC(1));
                qcopy(matrix[i],((char *)moby->rot_rows)+i*16);
            }
            mat_get_euler_angles(matrix,moby->rot);
            SetAnimation(moby,9,0,25);
            moby->flags&=0xEFFF;
        }
        vars->move.velocity[2]-=vars->move.gravity;
        hero_set_control_motion_and_step(moby,vars->move.velocity);
        FastVecScale(vars->spin,vars->spin,0.98f);
        *(VecQuad *)zero=0;
        zero[2]=vars->info.aim_height;
        (*(VecQuad *)delta=*(VecQuad *)zero);
        moby_rotate_about_point(moby,delta,vars->spin[0],vars->spin[1],vars->spin[2]);
        euler_rotation_basis(moby->rot_rows,moby->rot);
        if (moby->position[2]<*(float *)((u8 *)(arena_get_center_point((char *)moby->parent)) + 8)+5.0f || !math_random_int_below(450) || moby->state_time>=301) {
            moby_set_anim_type_three_pal(moby,0,-1);
            enemy_reset_to_idle_pal(moby);
        }
        break;
    }
    enemy_count_frames_draw_glow(moby);
}
