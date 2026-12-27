#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "structs/impact.h"
extern int g_hollow_world_l11 __attribute__((sda));
extern CameraSystem g_camera_l11;
extern void enemy_reset_to_idle_pal(char *);
extern char *arena_get_center_point(Moby *);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern void enemy_update_target_lock(char *);
extern int arena_is_point_in_inner_zone(Moby *,void *);

/* Initializes the object, adjusts hit velocity, and keeps active movement near its target. */
void flying_enemy_hit_and_init_pal(Moby *moby) {
    JobaEnemy3Vars *vars=moby->pvars;
    Impact *hit;
    float v[4], angle, z;
    if (moby->state==0) {
        vars->info.look_range=FloatToInt(15.0f);
        vars->info.look_height=FloatToInt(4.0f);
        vars->info.is_living=1;
        ((char *)vars->blocks.move)=((char *)&vars->move.radius);
        angle=math_random_float_range(15.0f,40.0f)*DEG(1);
        if(math_random_int_below(2)) angle=-angle;
        vars->angle=angle;
        if(math_random_int_below(2)==1) moby->flags|=MOBY_MIRRORED;
        vars->has_attack_turn=0;
        vars->reaction.state=10;
        vars->reaction.behavior=4;
        vars->reaction.height=0.65f;
        vars->reaction.radius=0.6f;
        vars->move.radius=0.6f;
        vars->move.clearance=0.05f;
        vars->reaction.bounce=0.4f;
        vars->move.max_step_up=0.4f;
        vars->move.max_step_down=0.4f;
        vars->move.arrive_distance=0.01f;
        vars->move.max_slope=DEG(90);
        vars->move.walk_angle=DEG(30);
        vars->move.gravity=PAL_ACCEL(PER_SEC_SQ(10));
        vars->info.weight=3;
        enemy_reset_to_idle_pal(moby);
    }
    if(moby->behavior>=2) {
        hit=moby_get_hit(moby,0x10000,1);
        if(hit) {
            Moby *other=hit->source;
            if(other && !moby->in_view &&
            (other->oclass==MOBY_CLASS_SND_EMITTER || other->oclass==MOBY_CLASS_BEAM_HAZARD)) (hit->damage)=0;
            if(vars->was_hit) {
                char *velocity=hit->push;
                FastVecSub(v,(float *)arena_get_center_point(moby->parent),moby->position);
                v[2]=0;
                vec_scale_to_length(v,v,1.0f);
                vec_scale_to_length(v,v,FastVecDot(velocity,v));
                angle=FastVecLength(velocity);
                FastVecSub((float *)velocity,velocity,v);
                vec_scale_to_length(velocity,velocity,angle);
            }
        }
        if(moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0)==5) {
            (*(int *)vars->reaction.spin)=0;
            (vars->reaction.spin[1])=PAL_SPEED(PER_SEC(DEG(2880)));
        }
        enemy_update_target_lock(moby);
        if(vars->was_hit) {
            matrix_from_basis_rows(vars->rot_rows,moby->rot_rows);
            gravity_get_up_direction(moby->position,&vars->pad_220[32],0);
            if(!arena_is_point_in_inner_zone(moby->parent,moby->position)) {
                (vars->info.health)=0;
                moby_set_state(moby,JOBA_FLYER_IS_THROWN_OUT,4);
            }
            if(moby->state!=JOBA_FLYER_IS_THROWN_OUT) {
                z=moby->position[2];
                FastVecSub(v,moby->position,(float *)arena_get_center_point(moby->parent));
                v[2]=0;
                if(vector_length_sq(v)>225.0f) {
                    vec_scale_to_length(v,v,15.0f);
                    FastVecAdd(moby->position,v,arena_get_center_point(moby->parent));
                    moby->position[2]=z;
                }
            }
        }
    }
    if(!vars->was_hit && moby->state!=JOBA_FLYER_IS_THROWN_OUT && !g_hollow_world_l11) {
        moby->flags|=MOBY_HAS_SHADOW;
        if(moby->in_view && fast_vec_dist(moby->position,g_camera_l11.pos)<24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range=22;
        }
    } else moby->flags&=0xFBFF;
    if(moby->state>=2 && vars->info.morph==2) enemy_reset_to_idle_pal(moby);
}
