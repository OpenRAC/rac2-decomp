#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LaserBotVars {
    /* 0x00 */ u8 pad_00[0x130];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x74];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ u8 pad_1C0[0xC0];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 cuboid_index;
    /* 0x298 */ u8 pad_298[0x4];
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0x8C];
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ u8 pad_32E[0x6];
    /* 0x334 */ u16 unk_334;
    /* 0x336 */ u16 unk_336;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 pad_33C[0x4];
    /* 0x340 */ s32 voice_index;
} LaserBotVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; struct { float x,y,z,w; } v; } VecE2D8;
extern VecE2D8 g_laser_bot_beam_point SDATA(D_L03_001B1C30);
extern float g_laser_bot_turn_rate __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern u8 g_effect_descriptor_default[] __attribute__((sda));
extern u8 *g_linked_effect_records;
extern u8 *g_path_l03_entry_table[];
extern void laser_bot_init_check_hit(u8 *);
extern void robot_update_timers(u8 *);
extern void laser_bot_trace_beam(u8 *);
extern void DrawBeamQuadsAndRingTrail(u8 *);
extern int IsPointInCuboid(void *, int);
extern void snd_stop_voice(int);
extern int moby_dispatch_action_by_kind(void *,void *);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void moby_set_flag_bit(void *,int);
extern float math_fabs(float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void transform_vector(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void part_spawn_masked_debris(void *,float,float,int,void *,float,float,int);
extern int PlayMobySound(int,int,void *);
extern void SetDeathBits(void *,int,int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern f32 ApproachValue(void *,float,float);
extern float FastAddRotations(float,float);
extern int moby_l01_turn_toward_target(void *,void *);
extern void gfx_add_draw_callback_first(void *,void *);
extern int coll_test_point(void *,float,int,void *);
extern void DeleteMoby(void *);
extern float fast_arc_tan(float,float);
extern float FastSin(float);
/* Hands back func_002B50E0's int in v0 (L02_003F0798.c declares it the same way). */
extern int moby_step_at_own_position_factor(void *,float);
extern int coll_sweep_from_object(void *,void *,int,float,float,float,int,int,int);
extern int moby_fuse_linked_objects(void *,void *,void *,void *,int);

/* Runs the laser bot: it follows its path, fires a laser beam and blows up when hit. */
void laser_bot_update(Moby *entity) {
    LaserBotVars *state = entity->pvars;
    int flags;
    u8 *path;
    VecE2D8 point, delta;
    float angle;
    laser_bot_init_check_hit(entity);
    switch (entity->behavior) {
    case 0:
        if (state->cuboid_index != -1) {
            if (!IsPointInCuboid(g_camera_pose_buffer,state->cuboid_index)) {
                if (state->voice_index != -1) {
                    snd_stop_voice(state->voice_index);
                    state->voice_index = -1;
                }
                entity->in_view = 0;
                entity->flags |= 1;
                return;
            }
            entity->in_view = 1;
            entity->flags &= 0xFFFE;
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(entity,(u8 *)state+0x60);
        if (flag_set_first_pending(entity)) {
            if (state->voice_index != -1) {
                snd_stop_voice(state->voice_index);
                state->voice_index = -1;
            }
        }
        if ((flags & 1) || math_fabs(entity->rot[1]) > 0.1f) {
            matrix_mul_vec3(&point,&g_laser_bot_beam_point,entity->rot_rows);
            FastVecAdd(&point,&point,entity->position);
            SpawnExplosion(&point,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
            FastVecSub(&delta,entity->position,g_hero.motion.pos);
            delta.v.z = 0;
            vec_scale_to_length(&delta,&delta,0.10000001f);
            part_spawn_masked_debris(entity,3.0f,6.0f,31,&delta,3.0f,6.0f,255);
            PlayMobySound(3,0,entity);
            SetDeathBits(entity,0,3);
            DeleteMoby(entity);
            return;
        }
        if (flags & 2) {
            if (state->unk_288) {
                moby_set_state(entity,4,1);
                if (entity->next_seq) anim_start_blended(entity,0,0,10);
            } else {
                moby_set_state(entity,3,0);
                if (entity->next_seq) anim_start_blended(entity,0,0,10);
            }
        }
        break;
    }
    switch (entity->state) {
    case 3:
        path = g_path_l03_entry_table[state->unk_280];
        if (flag_set_first_pending(entity)) {
            state->unk_334=0;
            state->unk_336=0;
        } else if (flag_is_third_pending_set(entity)) {
            moby_set_flag_bit(entity,0);
            state->unk_134=0.0027777778f;
            state->unk_130=0.0027777778f;
            state->unk_138=0;
        }
        ApproachValue((u8 *)state+0x33C,6.0f,0.050000004f);
        laser_bot_trace_beam(entity);
        entity->rot[2]=FastAddRotations(entity->rot[2],g_laser_bot_turn_rate*0.0002908882452175021f);
        if (moby_l01_turn_toward_target(entity,path+(state->unk_32C*16+16))&0x80)
            state->unk_32C=(state->unk_32C+1)%*(s32 *)((u8 *)path + 0);
        if (entity->state_time>=6) gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        break;
    case 2:
        if (!state->unk_290) {
            PlayMobySound(4,0,entity);
            state->unk_290=1;
        }
        point.q=0; point.v.x=6.0f; point.v.w=1.0f;
        transform_vector(&point,&point,g_linked_effect_records+state->unk_284*128);
        if (moby_l01_turn_toward_target(entity,&point)&0x80) moby_set_state(entity,3,-1);
        break;
    case 6:
        point.q=0;point.v.z=0.5f;
        matrix_mul_vec3(&point,&point,entity->rot_rows);
        moby_transform_joint_to_world(state->unk_338,2,&delta);
        qcopy(entity->position,&delta);
        entity->position[2]-=0.75f;
        FastVecSub(entity->position,entity->position,&point);
        ApproachValue(&entity->rot[1],1.5707964f,0.10471977f);
        ApproachValue((u8 *)state+0x33C,10.0f,0.06666667f);
        laser_bot_trace_beam(entity);
        gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        break;
    case 7:
        state->unk_1B0[2]-=0.004166667f;
        FastVecAdd(entity->position,entity->position,state->unk_1B0);
        point.q=0;point.v.z=0.5f;
        matrix_mul_vec3(&point,&point,entity->rot_rows);
        FastVecAdd(&point,&point,entity->position);
        laser_bot_trace_beam(entity);
        gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        if (coll_test_point(&point,0.5f,0,entity)) {
            matrix_mul_vec3(&delta,&g_laser_bot_beam_point,entity->rot_rows);
            FastVecAdd(&delta,&delta,entity->position);
            SpawnExplosion(&delta,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
            part_spawn_masked_debris(entity,3.0f,6.0f,31,g_effect_descriptor_default,3.0f,6.0f,255);
            DeleteMoby(entity);
            return;
        }
        break;
    case 4:
        if (g_hero.vehicle_mode == HERO_AS_CLANK) moby_set_state(entity,5,-1);
        break;
    case 5:
        state->unk_29C=FastAddRotations(state->unk_29C,0.10471977f);
        angle=fast_arc_tan(g_hero.motion.pos[0]-entity->position[0],g_hero.motion.pos[1]-entity->position[1]);
        moby_step_at_own_position_factor(entity,FastAddRotations(angle,FastSin(state->unk_29C)*0.087266475f));
        laser_bot_trace_beam(entity);
        if (entity->state_time>=6) gfx_add_draw_callback_first(DrawBeamQuadsAndRingTrail,entity);
        if (g_hero.vehicle_mode!=HERO_AS_CLANK) moby_set_state(entity,4,-1);
        break;
    case 9:
        if (flag_set_first_pending(entity)) {
            if (state->voice_index!=-1) {
                snd_stop_voice(state->voice_index);
                state->voice_index=-1;
            }
        }
        if (flag_is_third_pending_set(entity)) {
            moby_set_flag_bit(entity,0);
            moby_set_state(entity,2,0);
            entity->flags=(entity->flags&0xFFBE)|0x1000;
            entity->collision=*(s32 *)((u8 *)entity->pclass + 0x10);
            coll_sweep_from_object(entity,entity->position,0x10001,0.5f,2.0f,1.0f,0,1,0);
            { u8 *transform=g_linked_effect_records+state->unk_284*128;
            moby_fuse_linked_objects(entity,transform+0x30,transform+0x70,0,0); }
            entity->unk_7F=0;
        }
        entity->collision=0;
        entity->flags=(entity->flags|0x41)&0xEFFF;
        break;
    }
    robot_update_timers(entity);
}
