#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"


#include "pvars/laser_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef union { VecQuad q; struct { float x,y,z,w; } v; } VecE2D8;
extern VecE2D8 g_laser_bot_beam_point SDATA(D_L03_001B1C30);
extern float g_laser_bot_turn_rate __attribute__((sda));
extern CameraSystem g_camera_l03;
extern Vec4 g_zero_vector_l03 __attribute__((sda));
extern Cuboid *g_cuboids_l03;
extern LevelPath *g_paths_l03[];
extern void laser_bot_init_check_hit_pal(u8 *);
extern void robot_update_timers(u8 *);
extern void laser_bot_trace_beam(u8 *);
extern void DrawBeamQuadsAndRingTrail(u8 *);
extern void *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void part_spawn_masked_debris_pal(void *,float,float,int,void *,float,float,int);
extern void SetDeathBits_pal(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_turn_toward_target_l01_pal(void *,void *);
extern int coll_test_point(void *,float,int,void *);
extern int moby_step_at_own_position_factor_pal(void *,float);
extern int coll_sweep_from_object(void *,void *,int,float,float,float,int,int,int);

/* Laser bot state machine: moves along its path, traces and draws its beam, falls and explodes when killed (PAL). */
void laser_bot_update_pal(Moby *entity) {
    LaserBotVars *state = entity->pvars;
    int flags;
    LevelPath *path;
    VecE2D8 point, delta;
    float angle;
    laser_bot_init_check_hit_pal(entity);
    switch (entity->behavior) {
    case LASER_BOT_IS_CALM:
        if (state->cuboid_index != -1) {
            if (!IsPointInCuboid((unsigned char *)g_camera_l03.pos,state->cuboid_index)) {
                if (state->voice_index != -1) {
                    snd_stop_voice(state->voice_index);
                    state->voice_index = -1;
                }
                entity->in_view = 0;
                entity->flags |= MOBY_HIDDEN;
                return;
            }
            entity->in_view = 1;
            entity->flags &= ~MOBY_HIDDEN;
        }
        break;
    case LASER_BOT_WAS_HIT:
        flags = moby_update_hit_reaction(entity,&state->reaction.fade.timer);
        if (moby_enters_state(entity)) {
            if (state->voice_index != -1) {
                snd_stop_voice(state->voice_index);
                state->voice_index = -1;
            }
        }
        if ((flags & 1) || math_fabs(entity->rot[1]) > 0.1f) {
            matrix_mul_vec3(&point,&g_laser_bot_beam_point,entity->rot_rows);
            FastVecAdd(&point,&point,entity->position);
            SpawnExplosion_pal(&point,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
            FastVecSub(&delta,entity->position,g_hero.motion.pos);
            delta.v.z = 0;
            vec_scale_to_length(&delta,&delta,0.120000005f);
            part_spawn_masked_debris_pal(entity,3.0f,6.0f,31,&delta,3.0f,6.0f,255);
            PlayMobySound(3,0,entity);
            SetDeathBits_pal(entity,0,3);
            DeleteMoby(entity);
            return;
        }
        if (flags & 2) {
            if (state->is_awake) {
                moby_set_state(entity,LASER_BOT_WAITS_FOR_CLANK,1);
                if (entity->next_seq) anim_start_blended_pal(entity,0,0,8);
            } else {
                moby_set_state(entity,LASER_BOT_FOLLOWS_PATH,LASER_BOT_IS_CALM);
                if (entity->next_seq) anim_start_blended_pal(entity,0,0,8);
            }
        }
        break;
    }
    switch (entity->state) {
    case LASER_BOT_FOLLOWS_PATH:
        path = g_paths_l03[state->path];
        if (moby_enters_state(entity)) {
            state->trail_slot=0;
            state->shots=0;
        } else if (moby_is_switched_on(entity)) {
            moby_switch(entity,0);
            state->move.braking=PAL_ACCEL(PER_SEC_SQ(10));
            state->move.accel=PAL_ACCEL(PER_SEC_SQ(10));
            state->move.max_speed=0;
        }
        ApproachValue(&state->speed,6.0f,0.060000002f);
        laser_bot_trace_beam(entity);
        entity->rot[2]=FastAddRotations(entity->rot[2],g_laser_bot_turn_rate*PAL_SPEED(DEG_PER_SEC(1)));
        if (moby_turn_toward_target_l01_pal(entity,&path->points[state->path_point])&0x80)
            state->path_point=(state->path_point+1)%path->count;
        if (entity->state_time>=6) gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        break;
    case LASER_BOT_GOES_TO_PATH:
        if (!state->has_noticed) {
            PlayMobySound(4,0,entity);
            state->has_noticed=1;
        }
        point.q=0; point.v.x=6.0f; point.v.w=1.0f;
        transform_vector(&point,&point,&g_cuboids_l03[state->home_cuboid]);
        if (moby_turn_toward_target_l01_pal(entity,&point)&0x80) moby_set_state(entity,LASER_BOT_FOLLOWS_PATH,-1);
        break;
    case 6:
        point.q=0;point.v.z=0.5f;
        matrix_mul_vec3(&point,&point,entity->rot_rows);
        moby_transform_joint_to_world(state->gun,2,&delta);
        qcopy(entity->position,&delta);
        entity->position[2]-=0.75f;
        FastVecSub(entity->position,entity->position,&point);
        ApproachValue(&entity->rot[1],(PI / 2),PAL_SPEED(PER_SEC(DEG(360))));
        ApproachValue(&state->speed,10.0f,PAL_SPEED(PER_SEC(4)));
        laser_bot_trace_beam(entity);
        gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        break;
    case 7:
        state->move.velocity[2]-=0.006f;
        FastVecAdd(entity->position,entity->position,state->move.velocity);
        point.q=0;point.v.z=0.5f;
        matrix_mul_vec3(&point,&point,entity->rot_rows);
        FastVecAdd(&point,&point,entity->position);
        laser_bot_trace_beam(entity);
        gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        if (coll_test_point(&point,0.5f,0,entity)) {
            matrix_mul_vec3(&delta,&g_laser_bot_beam_point,entity->rot_rows);
            FastVecAdd(&delta,&delta,entity->position);
            SpawnExplosion_pal(&delta,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
            part_spawn_masked_debris_pal(entity,3.0f,6.0f,31,&g_zero_vector_l03,3.0f,6.0f,255);
            DeleteMoby(entity);
            return;
        }
        break;
    case LASER_BOT_WAITS_FOR_CLANK:
        if (g_hero.vehicle_mode == HERO_AS_CLANK) moby_set_state(entity,LASER_BOT_SHOOTS_AT_CLANK,-1);
        break;
    case LASER_BOT_SHOOTS_AT_CLANK:
        state->wobble_phase=FastAddRotations(state->wobble_phase,PAL_SPEED(PER_SEC(DEG(360))));
        angle=fast_arc_tan(g_hero.motion.pos[0]-entity->position[0],g_hero.motion.pos[1]-entity->position[1]);
        moby_step_at_own_position_factor_pal(entity,FastAddRotations(angle,FastSin(state->wobble_phase)*PAL_TO_USA_SPEED(PER_SEC(DEG(360)))));
        laser_bot_trace_beam(entity);
        if (entity->state_time>=6) gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        if (g_hero.vehicle_mode!=HERO_AS_CLANK) moby_set_state(entity,LASER_BOT_WAITS_FOR_CLANK,-1);
        break;
    case LASER_BOT_IS_OFF:
        if (moby_enters_state(entity)) {
            if (state->voice_index!=-1) {
                snd_stop_voice(state->voice_index);
                state->voice_index=-1;
            }
        }
        if (moby_is_switched_on(entity)) {
            moby_switch(entity,0);
            moby_set_state(entity,LASER_BOT_GOES_TO_PATH,LASER_BOT_IS_CALM);
            entity->flags=(entity->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            entity->collision=entity->pclass->collision;
            coll_sweep_from_object(entity,entity->position,0x10001,0.5f,2.0f,1.0f,0,1,0);
            { Cuboid *transform=&g_cuboids_l03[state->home_cuboid];
            moby_fuse_linked_objects(entity,transform->position,transform->rotation,0,0); }
            entity->death_count=0;
        }
        entity->collision=0;
        entity->flags=(entity->flags|0x41)&0xEFFF;
        break;
    }
    robot_update_timers(entity);
}
