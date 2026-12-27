#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"

/* vehicle_handle_collision_pal, the PAL copy of vehicle_handle_collision: the same C, where rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal; rename hero_l08_set_move_state becomes hero_l08_set_move_state_pal; rename anim_start_blended becomes anim_start_blended_pal; rename set_hero_animation becomes set_hero_animation_pal. */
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
extern void reflect_vector(void *,void *,void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern int hero_l08_set_move_state_pal(int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_place_at_stored_transform(void *),set_hero_animation_pal(int,int,float);

/* Resolve the movement probes and update the g_coll_hit_position_l08 response. */
int vehicle_handle_collision_pal(Moby *object, void *previous)
{
    Vec4 temporary, point;
    VehicleHandleVars *state=object->pvars;
    int hit,index,result;
    float whole,part,drop;

    vec_scale_to_length(&temporary,object->rot_rows,g_vehicle_bounce_scale_b);
    FastVecAdd(&point,&temporary,object->position);
    vec_scale_to_length(&temporary,object->rot_rows[2],g_vehicle_bounce_scale_a);
    FastVecAdd(&point,&point,&temporary);
    hit=coll_test_point(&point,0,g_vehicle_collision_probe_z,g_hero.moby);
    if (!hit) {
        moby_transform_joint_to_world(object,1,&temporary);
        hit=CollLine(&point,&temporary,0x10,g_hero.moby,0);
        if (!hit) {
            moby_transform_joint_to_world(object,4,&temporary);
            hit=CollLine(&point,&temporary,0x10,g_hero.moby,0);
            if (!hit) {
                qcopy(&point,previous);
                qcopy(&temporary,state);
                hit=CollLine(previous,state,0x10,g_hero.moby,0);
            }
        }
        if (hit) {
            whole=fast_vec_dist(&point,&temporary);
            part=fast_vec_dist(&point,(char *)g_collision_hit_l08.point.i);
            FastVecSub((char *)g_collision_hit_l08.pushed.i,&point,&temporary);
            vec_scale_to_length((char *)g_collision_hit_l08.pushed.i,(char *)g_collision_hit_l08.pushed.i,whole-part);
            FastVecAdd((char *)g_collision_hit_l08.pushed.i,(char *)g_collision_hit_l08.pushed.i,&point);
        }
    }
    if (hit) {
        SpawnExplosionEffects_pal(object,&g_zero_vector_l08,(char *)g_collision_hit_l08.point.i,0.0f,0.0f,3,3,3,0.0f,0.0f,9.0f,0.8f,-1,0.0f,0,3,-1,7,0x810001);
        if (!state->hit_delay) {
            snd_play_from_class_bank(4,0,object,0x988);
            state->hit_delay=12;
        }
        FastVecSub(&point,state,&point);
        FastVecAdd((char *)g_collision_hit_l08.pushed.i,(char *)g_collision_hit_l08.pushed.i,&point);
        if (g_current_map_index!=LEVEL_DOBBO && (result=GetCollHitMaterial())==1) {
            g_weapon_anim_blend_a_end_l08=g_vehicle_saved_x;
            g_weapon_anim_blend_b_end_l08=g_vehicle_saved_y;
            state->boost_frames=0;
            hero_l08_set_move_state_pal(HERO_STATE_IDLE,1);
            if (object->next_seq) anim_start_blended_pal(object,0,0,10);
            index=state->checkpoint_index;
            if (index>0) {
                qcopy(state,g_moby_pool_start_l08[index].position);
                moby_place_at_stored_transform(object);
            }
            moby_set_state(object,1,-1);
            g_hero.health.hp=result;
        } else {
            qcopy(state,(char *)g_collision_hit_l08.pushed.i);
            reflect_vector(state->bounce_velocity,state->bounce_velocity,(char *)g_collision_hit_l08.normal.i);
            FastVecScale(state->bounce_velocity,state->bounce_velocity,g_vehicle_collision_velocity_scale);
            drop=g_vehicle_fall_speed*PAL_ACCEL(PER_SEC_SQ(1));
            state->bounce_velocity[2]-=drop;
            if (object->state!=9) {
                if (state->bounce_velocity[2]>0.0f) state->bounce_velocity[2]=-drop;
                set_hero_animation_pal(0x80,0,12.0f);
                moby_set_state(object,9,-1);
            }
            FastVecAdd(object->position,object->position,state->bounce_velocity);
        }
    }
    return hit;
}
