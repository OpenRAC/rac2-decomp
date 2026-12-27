#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"

/* vehicle_handle_collision_pal, the PAL copy of vehicle_handle_collision: the same C, where rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal; rename hero_set_move_state_l08 becomes hero_set_move_state_l08_pal; rename anim_start_blended becomes anim_start_blended_pal; rename set_hero_animation becomes set_hero_animation_pal. */
#include "enums/level.h"
#include "pvars/vehicle_handle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern CollisionHit g_collision_hit_l08;
extern Vec4 g_zero_vector_l08 MACRO_ADDR;
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern float g_vehicle_bounce_scale_b __attribute__((sda)), g_vehicle_bounce_scale_a __attribute__((sda));
extern float g_vehicle_collision_probe_z __attribute__((sda));
extern float g_vehicle_collision_velocity_scale __attribute__((sda)), g_vehicle_fall_speed __attribute__((sda));
extern float g_vehicle_saved_x MACRO_ADDR, g_vehicle_saved_y MACRO_ADDR;
extern float g_weapon_anim_blend_a_end_l08 MACRO_ADDR, g_weapon_anim_blend_b_end_l08 MACRO_ADDR;
extern int g_current_map_index;
extern int coll_test_point(void *,int,float,void *);
extern int CollLine(void *,void *,int,void *,void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern int hero_set_move_state_l08_pal(int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_place_at_stored_transform(void *),set_hero_animation_pal(int,int,float);

/* Resolve the movement probes and update the g_coll_hit_position_l08 response. */
int vehicle_handle_collision_pal(Moby *object, void *prev_pos)
{
    Vec4 temp_vec, hit_point;
    VehicleHandleVars *vars=object->pvars;
    int hit,index,result;
    float full_dist,part_dist,fall_speed;

    vec_scale_to_length(&temp_vec,object->rot_rows,g_vehicle_bounce_scale_b);
    FastVecAdd(&hit_point,&temp_vec,object->position);
    vec_scale_to_length(&temp_vec,object->rot_rows[2],g_vehicle_bounce_scale_a);
    FastVecAdd(&hit_point,&hit_point,&temp_vec);
    hit=coll_test_point(&hit_point,0,g_vehicle_collision_probe_z,g_hero.moby);
    if (!hit) {
        moby_transform_joint_to_world(object,1,&temp_vec);
        hit=CollLine(&hit_point,&temp_vec,0x10,g_hero.moby,0);
        if (!hit) {
            moby_transform_joint_to_world(object,4,&temp_vec);
            hit=CollLine(&hit_point,&temp_vec,0x10,g_hero.moby,0);
            if (!hit) {
                qcopy(&hit_point,prev_pos);
                qcopy(&temp_vec,vars);
                hit=CollLine(prev_pos,vars,0x10,g_hero.moby,0);
            }
        }
        if (hit) {
            full_dist=fast_vec_dist(&hit_point,&temp_vec);
            part_dist=fast_vec_dist(&hit_point,(char *)g_collision_hit_l08.point.i);
            FastVecSub((char *)g_collision_hit_l08.pushed.i,&hit_point,&temp_vec);
            vec_scale_to_length((char *)g_collision_hit_l08.pushed.i,(char *)g_collision_hit_l08.pushed.i,full_dist-part_dist);
            FastVecAdd((char *)g_collision_hit_l08.pushed.i,(char *)g_collision_hit_l08.pushed.i,&hit_point);
        }
    }
    if (hit) {
        SpawnExplosionEffects_pal(object,&g_zero_vector_l08,(char *)g_collision_hit_l08.point.i,0.0f,0.0f,3,3,3,0.0f,0.0f,9.0f,0.8f,-1,0.0f,0,3,-1,7,0x810001);
        if (!vars->hit_delay) {
            snd_play_from_class_bank(4,0,object,0x988);
            vars->hit_delay=12;
        }
        FastVecSub(&hit_point,vars,&hit_point);
        FastVecAdd((char *)g_collision_hit_l08.pushed.i,(char *)g_collision_hit_l08.pushed.i,&hit_point);
        if (g_current_map_index!=LEVEL_DOBBO && (result=GetCollHitMaterial())==1) {
            g_weapon_anim_blend_a_end_l08=g_vehicle_saved_x;
            g_weapon_anim_blend_b_end_l08=g_vehicle_saved_y;
            vars->boost_frames=0;
            hero_set_move_state_l08_pal(HERO_STATE_IDLE,1);
            if (object->next_seq) anim_start_blended_pal(object,0,0,10);
            index=vars->checkpoint_index;
            if (index>0) {
                qcopy(vars,g_moby_pool_start_l08[index].position);
                moby_place_at_stored_transform(object);
            }
            moby_set_state(object,1,-1);
            g_hero.health.hp=result;
        } else {
            qcopy(vars,(char *)g_collision_hit_l08.pushed.i);
            reflect_vector(vars->bounce_velocity,vars->bounce_velocity,(char *)g_collision_hit_l08.normal.i);
            FastVecScale(vars->bounce_velocity,vars->bounce_velocity,g_vehicle_collision_velocity_scale);
            fall_speed=g_vehicle_fall_speed*PAL_ACCEL(PER_SEC_SQ(1));
            vars->bounce_velocity[2]-=fall_speed;
            if (object->state!=9) {
                if (vars->bounce_velocity[2]>0.0f) vars->bounce_velocity[2]=-fall_speed;
                set_hero_animation_pal(0x80,0,12.0f);
                moby_set_state(object,9,-1);
            }
            FastVecAdd(object->position,object->position,vars->bounce_velocity);
        }
    }
    return hit;
}
