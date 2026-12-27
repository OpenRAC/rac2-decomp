#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

extern int g_hollow_world_l11 __attribute__((sda));
extern CollisionHit g_collision_hit_l11 NOT_SDA;
extern void flying_enemy_hit_and_init(char *),enemy_count_frames_draw_glow(char *),enemy_reset_to_idle(char *);
extern void enemy_pick_random_home_spot(char *,char *);
extern int enemy_aim_at_group_entity_in_cone_short(char *,void *);
extern char *arena_get_center_point(char *);
extern int arena_is_point_in_polygon(char *,void *);

extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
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
void flying_enemy_update_l11(Moby *moby)
{
    float target_pos[4],delta[4],zero[4],matrix[4][4];
    JobaEnemy3Vars *pvars=moby->pvars, *arena_center;
    float target_heading,heading_error,distance;
    int i,action_flags,path_clear;
    float *spin;
    if (moby->state==1) return;
    if (pvars->was_hit && !g_hollow_world_l11 && moby->state!=JOBA_FLYER_IS_THROWN_OUT && moby->state!=JOBA_FLYER_IS_HIT) return;
    flying_enemy_hit_and_init(moby);
    if (moby->state==1) return;
    if (pvars->was_hit && !g_hollow_world_l11) return;
    if (!pvars->is_dying) {
        pvars->target=0;
        if (moby->behavior==3) {
            moby_set_state(moby,JOBA_FLYER_STARTS_FIGHT,2);
            if (math_random_int_below(2)) {
                SetAnimation(moby,1,0,10);
            } else SetAnimation(moby,4,0,10);
        }
    }
    arena_center=0;
    if (moby->parent) arena_center=arena_get_center_point((char *)moby->parent);
    if (pvars->target) (*(VecQuad *)target_pos=*(VecQuad *)((char *)pvars->target+0x10)); else (*(VecQuad *)target_pos=*(VecQuad *)g_hero.motion.pos);
    if (pvars->was_hit) {
        FastVecSub(delta,target_pos,moby->position);
        target_heading=0;
        heading_error=vec_get_heading_angle(moby,delta,pvars->rot_rows);
    } else {
        target_heading=fast_arc_tan(target_pos[0]-moby->position[0],target_pos[1]-moby->position[1]);
        heading_error=FastDiffRots(target_heading,moby->rot[2]);
    }
    distance=fast_vec_dist(moby->position,target_pos);
    if (moby->behavior==2) {
        if (flag_set_second_pending(moby)) {
            SetAnimation(moby,6,0,10);
            moby->command=0;
            moby_set_controller_speed_limits(moby,PER_SEC_SQ(16),PER_SEC(8),DEG(0.4f),PER_SEC(DEG(720)));
            enemy_pick_random_home_spot(moby,arena_center);
            moby->state_time=10000;
        }
        if (moby->command==1 && moby->state_time>=301) {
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
        if (pvars->is_dying) {
            moby_set_state(moby,JOBA_FLYER_IS_PUSHED,3);
            SetAnimation(moby,2,0,10);
        }
        {
            char *home=(char *)pvars->home;
            if (!moby->command && vec_distance_xy(moby->position,home)<0.5f) moby->command=1;
            else if (pvars->was_hit) moby_aim_at_target_offset(moby,home);
            else moby_turn_toward_target_l01(moby,home);
        }
    }
    switch (moby->state) {
    case JOBA_FLYER_STANDS:
        if (flag_set_first_pending(moby)) {
            moby->command=0;
            SetAnimation(moby,1,0,0);
            moby->state_time=0;
        }
        if (!moby->command && pvars->state_frames<moby->state_time) {
            SetAnimation(moby,6,0,10);
            moby->command=1;
        } else if (moby->command==1) {
            if (arena_is_point_in_polygon((char *)moby->parent,moby->position)) moby_set_state(moby,JOBA_FLYER_STARTS_FIGHT,2);
            moby_turn_toward_target_l01(moby,arena_get_center_point((char *)moby->parent));
        }
        break;
    case JOBA_FLYER_TAKES_OFF:
        if (flag_set_first_pending(moby)) {
            SetAnimation(moby,6,0,10);
            moby->state_time=0;
        }
        vec_scale_to_length(zero,moby->rot_rows[2],pvars->move.clearance+pvars->move.radius);
        FastVecAdd(delta,moby->position,zero);
        path_clear=1;
        if (coll_test_point(delta,5,moby,pvars->move.radius) && (char *)g_collision_hit_l11.moby && g_collision_hit_l11.moby->oclass==MOBY_CLASS_ARACHNOID) path_clear=0;
        if (path_clear) {
            moby->collision=moby->pclass->collision;
            moby_set_state(moby,JOBA_FLYER_STARTS_FIGHT,2);
        }
        moby->position[2]+=PER_SEC(8);
        break;
    case JOBA_FLYER_STARTS_FIGHT: break;
    case JOBA_FLYER_IS_PUSHED:
        if (moby->anim_flags&2) moby_set_state(moby,JOBA_FLYER_CHASES,-1);
        break;
    case JOBA_FLYER_CHASES:
        if (flag_set_first_pending(moby)) SetAnimation(moby,6,0,15);
        if (moby->seq==5 && distance>14.0f) {
            SetAnimation(moby,6,0,4);
            moby_set_controller_speed_limits(moby,PER_SEC_SQ(16),PER_SEC(8),DEG(0.4f),PER_SEC(DEG(720)));
        } else if (moby->seq==6 && distance<9.0f) {
            SetAnimation(moby,5,0,4);
            moby_set_controller_speed_limits(moby,PER_SEC_SQ(8),PER_SEC(4),DEG(0.4f),PER_SEC(DEG(720)));
        }
        if (pvars->was_hit) {
            if (distance<3.0f && heading_error<DEG(1)) {
                moby_set_state(moby,JOBA_FLYER_BACKS_AWAY,-1);
                SetAnimation(moby,3,4,3);
            } else FlyByDistance(moby,target_pos,target_pos,distance);
        } else {
            if (distance<3.0f && heading_error<DEG(1)) {
                moby_set_state(moby,JOBA_FLYER_BACKS_AWAY,-1);
                SetAnimation(moby,3,4,3);
            } else if (distance>3.0f) {
                if (!enemy_aim_at_group_entity_in_cone_short(moby,moby->position)) moby_turn_toward_target_and_step(moby,target_pos,pvars->angle);
            } else moby_step_controller(moby,moby->position,target_heading);
        }
        break;
    case JOBA_FLYER_HITS:
        if (flag_set_first_pending(moby)) moby_set_controller_speed_limits(moby,PER_SEC_SQ(500),PER_SEC(100),DEG(0.2f),PER_SEC(DEG(360)));
        if (moby->seq==7) {
            if (moby_get_anim_value(moby)<=14.0f) {
                if (pvars->was_hit) moby_aim_at_target_offset(moby,target_pos);
                else moby_step_controller(moby,target_pos,target_heading);
                coll_test_hit_at_bone(moby, 0, 0.4f, pvars->info.damage, 1, 1.0f, 0, 1, 0);
            } else {
                moby_set_controller_speed_limits(moby,PER_SEC_SQ(200),PER_SEC(2),DEG(0.2f),PER_SEC(DEG(360)));
                vec_scale_to_length(delta,moby->rot_rows,-4.0f);
                FastVecAdd(delta,moby->position,delta);
                pvars->move.flags|=0x10;
                if (pvars->was_hit) moby_aim_at_target_offset(moby,delta); else moby_turn_toward_target_l01(moby,delta);
                pvars->move.flags&=~0x10;
                coll_test_hit_at_bone(moby, 0, 0.4f, pvars->info.damage, 1, 1.0f, 0, 1, 0);
            }
        }
        if (moby->anim_flags&2) {
            if (g_hero.damage_source_moby==moby) {
                SetAnimation(moby,2,0,10);
                moby_set_state(moby,JOBA_FLYER_IS_PUSHED,-1);
            } else moby_set_state(moby,JOBA_FLYER_CHASES,-1);
        }
        break;
    case JOBA_FLYER_BACKS_AWAY:
        if (!pvars->was_hit) moby_step_at_own_position_factor(moby,target_heading);
        if (moby->anim_flags&2) {
            SetAnimation(moby,7,4,3);
            moby_set_state(moby,JOBA_FLYER_HITS,-1);
        }
        break;
    case JOBA_FLYER_IS_HIT:
        action_flags=moby_dispatch_action_by_kind(moby,&pvars->reaction.fade.timer);
        if (moby->seq==8) {
            if (!math_random_int_below(30) || (action_flags&1)) {
                if (moby_get_anim_value(moby)<10.0f && pvars->was_hit && !math_random_int_below(2)) moby_set_state(moby,JOBA_FLYER_IS_THROWN_OUT,-1);
                else { moby_set_anim_type_three(moby,0,-1); enemy_reset_to_idle(moby); }
            }
        } else if (action_flags&2) {
            SetAnimation(moby,2,0,10);
            moby_set_state(moby,JOBA_FLYER_IS_PUSHED,3);
        }
        break;
    case JOBA_FLYER_IS_THROWN_OUT:
        if (flag_set_first_pending(moby)) {
            FastVecSub(pvars->move.velocity,arena_get_center_point((char *)moby->parent),moby->position);
            pvars->move.velocity[2]=0;
            vec_scale_to_length(pvars->move.velocity,pvars->move.velocity,math_random_float_range(3.0f,5.0f)*PER_SEC(1));
            pvars->was_hit=0;
            spin=(float *)pvars->spin;
            for (i=0;i<3;i++) {
                spin[i]=math_random_float_range(240.0f,720.0f)*DEG_PER_SEC(1);
                qcopy(matrix[i],((char *)moby->rot_rows)+i*16);
            }
            mat_get_euler_angles(matrix,moby->rot);
            SetAnimation(moby,9,0,30);
            moby->flags&=0xEFFF;
        }
        pvars->move.velocity[2]-=pvars->move.gravity;
        hero_set_control_motion_and_step(moby,pvars->move.velocity);
        FastVecScale(pvars->spin,pvars->spin,0.98f);
        *(VecQuad *)zero=0;
        zero[2]=pvars->info.aim_height;
        (*(VecQuad *)delta=*(VecQuad *)zero);
        moby_rotate_about_point(moby,delta,pvars->spin[0],pvars->spin[1],pvars->spin[2]);
        euler_rotation_basis(moby->rot_rows,moby->rot);
        if (moby->position[2]<*(float *)((u8 *)(arena_get_center_point((char *)moby->parent)) + 8)+5.0f || !math_random_int_below(450) || moby->state_time>=301) {
            moby_set_anim_type_three(moby,0,-1);
            enemy_reset_to_idle(moby);
        }
        break;
    }
    enemy_count_frames_draw_glow(moby);
}
