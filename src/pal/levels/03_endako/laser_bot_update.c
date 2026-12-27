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
extern int moby_l01_turn_toward_target_pal(void *,void *);
extern int coll_test_point(void *,float,int,void *);
extern int moby_step_at_own_position_factor_pal(void *,float);
extern int coll_sweep_from_object(void *,void *,int,float,float,float,int,int,int);

/* Laser bot state machine: moves along its path, traces and draws its beam, falls and explodes when killed (PAL). */
void laser_bot_update_pal(Moby *moby) {
    LaserBotVars *state = moby->pvars;
    int flags;
    LevelPath *path;
    VecE2D8 point, delta;
    float angle;
    laser_bot_init_check_hit_pal(moby);
    switch (moby->behavior) {
    case 0:
        if (state->cuboid_index != -1) {
            if (!IsPointInCuboid((unsigned char *)g_camera_l03.pos,state->cuboid_index)) {
                if (state->voice_index != -1) {
                    snd_stop_voice(state->voice_index);
                    state->voice_index = -1;
                }
                moby->in_view = 0;
                moby->flags |= 1;
                return;
            }
            moby->in_view = 1;
            moby->flags &= 0xFFFE;
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(moby,&state->reaction.fade.timer);
        if (flag_set_first_pending(moby)) {
            if (state->voice_index != -1) {
                snd_stop_voice(state->voice_index);
                state->voice_index = -1;
            }
        }
        if ((flags & 1) || math_fabs(moby->rot[1]) > 0.1f) {
            matrix_mul_vec3(&point,&g_laser_bot_beam_point,moby->rot_rows);
            FastVecAdd(&point,&point,moby->position);
            SpawnExplosion_pal(&point,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
            FastVecSub(&delta,moby->position,g_hero.motion.pos);
            delta.v.z = 0;
            vec_scale_to_length(&delta,&delta,0.120000005f);
            part_spawn_masked_debris_pal(moby,3.0f,6.0f,31,&delta,3.0f,6.0f,255);
            PlayMobySound(3,0,moby);
            SetDeathBits_pal(moby,0,3);
            DeleteMoby(moby);
            return;
        }
        if (flags & 2) {
            if (state->is_awake) {
                moby_set_state(moby,4,1);
                if (moby->next_seq) anim_start_blended_pal(moby,0,0,8);
            } else {
                moby_set_state(moby,3,0);
                if (moby->next_seq) anim_start_blended_pal(moby,0,0,8);
            }
        }
        break;
    }
    switch (moby->state) {
    case 3:
        path = g_paths_l03[state->path];
        if (flag_set_first_pending(moby)) {
            state->trail_slot=0;
            state->shots=0;
        } else if (flag_is_third_pending_set(moby)) {
            moby_set_flag_bit(moby,0);
            state->move.braking=PAL_ACCEL(PER_SEC_SQ(10));
            state->move.accel=PAL_ACCEL(PER_SEC_SQ(10));
            state->move.max_speed=0;
        }
        ApproachValue(&state->speed,6.0f,0.060000002f);
        laser_bot_trace_beam(moby);
        moby->rot[2]=FastAddRotations(moby->rot[2],g_laser_bot_turn_rate*PAL_SPEED(DEG_PER_SEC(1)));
        if (moby_l01_turn_toward_target_pal(moby,&path->points[state->path_point])&0x80)
            state->path_point=(state->path_point+1)%path->count;
        if (moby->state_time>=6) gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,moby);
        break;
    case 2:
        if (!state->has_noticed) {
            PlayMobySound(4,0,moby);
            state->has_noticed=1;
        }
        point.q=0; point.v.x=6.0f; point.v.w=1.0f;
        transform_vector(&point,&point,&g_cuboids_l03[state->home_cuboid]);
        if (moby_l01_turn_toward_target_pal(moby,&point)&0x80) moby_set_state(moby,3,-1);
        break;
    case 6:
        point.q=0;point.v.z=0.5f;
        matrix_mul_vec3(&point,&point,moby->rot_rows);
        moby_transform_joint_to_world(state->gun,2,&delta);
        qcopy(moby->position,&delta);
        moby->position[2]-=0.75f;
        FastVecSub(moby->position,moby->position,&point);
        ApproachValue(&moby->rot[1],(PI / 2),PAL_SPEED(PER_SEC(DEG(360))));
        ApproachValue(&state->speed,10.0f,PAL_SPEED(PER_SEC(4)));
        laser_bot_trace_beam(moby);
        gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,moby);
        break;
    case 7:
        state->move.velocity[2]-=0.006f;
        FastVecAdd(moby->position,moby->position,state->move.velocity);
        point.q=0;point.v.z=0.5f;
        matrix_mul_vec3(&point,&point,moby->rot_rows);
        FastVecAdd(&point,&point,moby->position);
        laser_bot_trace_beam(moby);
        gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,moby);
        if (coll_test_point(&point,0.5f,0,moby)) {
            matrix_mul_vec3(&delta,&g_laser_bot_beam_point,moby->rot_rows);
            FastVecAdd(&delta,&delta,moby->position);
            SpawnExplosion_pal(&delta,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
            part_spawn_masked_debris_pal(moby,3.0f,6.0f,31,&g_zero_vector_l03,3.0f,6.0f,255);
            DeleteMoby(moby);
            return;
        }
        break;
    case 4:
        if (g_hero.vehicle_mode == HERO_AS_CLANK) moby_set_state(moby,5,-1);
        break;
    case 5:
        state->wobble_phase=FastAddRotations(state->wobble_phase,PAL_SPEED(PER_SEC(DEG(360))));
        angle=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
        moby_step_at_own_position_factor_pal(moby,FastAddRotations(angle,FastSin(state->wobble_phase)*PAL_TO_USA_SPEED(PER_SEC(DEG(360)))));
        laser_bot_trace_beam(moby);
        if (moby->state_time>=6) gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,moby);
        if (g_hero.vehicle_mode!=HERO_AS_CLANK) moby_set_state(moby,4,-1);
        break;
    case 9:
        if (flag_set_first_pending(moby)) {
            if (state->voice_index!=-1) {
                snd_stop_voice(state->voice_index);
                state->voice_index=-1;
            }
        }
        if (flag_is_third_pending_set(moby)) {
            moby_set_flag_bit(moby,0);
            moby_set_state(moby,2,0);
            moby->flags=(moby->flags&0xFFBE)|0x1000;
            moby->collision=moby->pclass->collision;
            coll_sweep_from_object(moby,moby->position,0x10001,0.5f,2.0f,1.0f,0,1,0);
            { Cuboid *transform=&g_cuboids_l03[state->home_cuboid];
            moby_fuse_linked_objects(moby,transform->position,transform->rotation,0,0); }
            moby->unk_7F=0;
        }
        moby->collision=0;
        moby->flags=(moby->flags|0x41)&0xEFFF;
        break;
    }
    robot_update_timers(moby);
}
