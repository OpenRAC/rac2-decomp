#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/particles.h"
#include "structs/hero.h"
#include "structs/collision.h"
/* creature_update_target_seeking_pal, the PAL copy of creature_update_target_seeking: the same C, where the timers take the 50 Hz
 * scale, the per-frame rates are rescaled and the animation calls blend over 8 frames instead of 10.
 * MobySpringTurn is void: see src/game/gameplay/creature_update_target_seeking.c. */
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/target_seeking_creature.h"
#include "pal_frames.h"

extern Moby *g_turret_target_moby;
extern int g_spherical_world, g_hollow_world;
extern CollisionHit g_collision_hit;
extern void moby_explode_and_hurt_nearby_pal(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void *FindBestTargetByReach(void *, float, float, float, float);
extern void MobySpringTurn(float, void *, void *, float, float, float);

/* Seeking creature AI: wanders, then chases the nearest target and explodes on contact (PAL: 50 Hz
 * timings). */
void creature_update_target_seeking_pal(Moby *object)
{
    float end[4], offset[4], scratch[4], front[4], back[4], matrix[4];
    TargetSeekingCreatureVars *state = object->pvars;
    Moby *target;
    char *position;
    float angle, choice;
    int hit;
    if (object->state && g_turret_target_moby) {
        copy_matrix_rotation(scratch,object->rot_rows);
        mat_get_euler_angles(scratch,end);
        moby_transform_point_and_rotation_by_parent(object,g_turret_target_moby,object->position,end,object->position,offset);
        euler_rotation_basis(object->rot_rows,offset);
        qcopy(object->rot,offset);
    }
    if (moby_get_hit(object,0x4010000,0)) moby_explode_and_hurt_nearby_pal(object);
    (state->frames)++;
    angle=fast_arc_tan(object->position[0]-g_hero.motion.pos[0],object->position[1]-g_hero.motion.pos[1]);
    part_queue_ground_shadow(object,0.5f);
    switch (object->state) {
    case 0:
        moby_set_state(object,SEEKER_STANDS,-1);
        break;
    case SEEKER_STANDS:
        if (object->anim_flags&2) {
            choice=math_random_float_range(0.0f,100.0f);
            if (choice>=0.0f && choice<25.0f) anim_start_blended_pal(object,0,0,PAL_FRAMES(10));
            if (choice>=25.0f && choice<50.0f) anim_start_blended_pal(object,4,0,PAL_FRAMES(10));
            if (choice>=50.0f && choice<75.0f) anim_start_blended_pal(object,1,0,PAL_FRAMES(10));
            if (choice>=75.0f && choice<100.0f && !g_hollow_world && !g_spherical_world) {
                vec_copy(scratch, object->position);
                *(char **)((u8 *)&state->target)=FindBestTargetByReach(scratch,1.5707965f,999.0f,-1.0f,-1.0f);
                if (*(char **)((u8 *)&state->target)) {
                    moby_set_state(object,SEEKER_JUMPS,-1);
                    anim_start_blended_pal(object,5,0,1);
                    object->anim_speed=1.7f;
                }
            }
        }
        if (vec_distance_xy(object->position,g_hero.motion.pos)<2.0f && !g_hollow_world && !g_spherical_world) {
            moby_set_state(object,SEEKER_CHASES,-1);
            anim_start_blended_pal(object,5,0,1);
            object->anim_speed=1.7f;
        }
        if (fast_dec_word_timer(&state->pick_timer)) {
            if (g_hollow_world) return;
            if (!g_spherical_world) {
                if (math_random_int_below(2)) {
                    moby_set_state(object,SEEKER_WALKS,-1);
                    state->pick_timer=((s32)(math_random_int_range(400,600)) * 5 + 2) / 6;
                    anim_start_blended_pal(object,2,0,8);
                } else {
                    moby_set_state(object,SEEKER_RESTS,-1);
                    state->pick_timer=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;
                    anim_start_blended_pal(object,3,0,8);
                }
            }
        }
        break;
    case SEEKER_JUMPS:
        target=*(char **)((u8 *)&state->target);
        choice=fast_arc_tan(*(float *)((u8 *)target + 0x10)-object->position[0],*(float *)((u8 *)target + 0x14)-object->position[1]);
        MobySpringTurn(choice,object,&state->turn_speed,PAL_ACCEL(DEG_PER_SEC_SQ(45)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(DEG(1)));
        vec_scale_to_length(offset,object->rot_rows,0.050000004f);
        FastVecAdd(end,object->position,offset);
        if (!moby_move_over_ground(object,object->position,end,0.5f,0.6f,0.25f,DEG(30),0)) moby_explode_and_hurt_nearby_pal(object);
        break;
    case SEEKER_RESTS:
        if (object->anim_flags&2) anim_start_blended_pal(object,3,0,PAL_FRAMES(10));
        if (fast_dec_word_timer(&state->pick_timer)) {
            moby_set_state(object,SEEKER_STANDS,-1);
            state->pick_timer=((s32)(math_random_int_range(120,600)) * 5 + 2) / 6;
            anim_start_blended_pal(object,math_random_int_below(2),0,8);
        }
        break;
    case SEEKER_WALKS:
        if (object->anim_flags&2) anim_start_blended_pal(object,2,0,2);
        if (vec_distance_xy(object->position,g_hero.motion.pos)<2.0f) {
            moby_set_state(object,SEEKER_CHASES,-1);
            anim_start_blended_pal(object,5,0,1);
        }
        if (fast_dec_word_timer(&state->pick_timer)) {
            moby_set_state(object,SEEKER_STANDS,-1);
            state->pick_timer=((s32)(math_random_int_range(400,600)) * 5 + 2) / 6;
        }
        MobySpringTurn(FastAddRotations(object->rot[2],math_random_float_range(-30.0f,30.0f)*DEG(1)),object,&state->turn_speed,PAL_ACCEL(DEG_PER_SEC_SQ(30)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
        vec_scale_to_length(offset,object->rot_rows,0.0050000004f);
        FastVecAdd(end,object->position,offset);
        if (!moby_move_over_ground(object,object->position,end,0.1f,0.5f,0.25f,DEG(30),0)) {
            MobySpringTurn(FastAddRotations(object->rot[2],math_random_float_range(20.0f,135.0f)*DEG(1)),object,&state->turn_speed,PAL_ACCEL(DEG_PER_SEC_SQ(10)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
        }
        break;
    case SEEKER_CHASES:
        position=((char *)object->position);
        vec_copy(scratch, object->position);
        *(char **)((u8 *)&state->target)=FindBestTargetByReach(scratch,1.5707965f,999.0f,-1.0f,-1.0f);
        target=*(char **)((u8 *)&state->target);
        if (target) {
            choice=fast_arc_tan(*(float *)((u8 *)target + 0x10)-object->position[0],*(float *)((u8 *)target + 0x14)-object->position[1]);
            MobySpringTurn(choice,object,&state->turn_speed,PAL_ACCEL(DEG_PER_SEC_SQ(45)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(DEG(1)));
            vec_scale_to_length(offset,object->rot_rows,0.050000004f);
            FastVecAdd(end,position,offset);
        }
        if (!moby_move_over_ground(object,position,end,0.5f,0.6f,0.25f,DEG(30),0)) {
            moby_explode_and_hurt_nearby_pal(object);
        } else if (FastDiffRots(angle,object->rot[2])>DEG(30)) {
            MobySpringTurn(angle,object,&state->turn_speed,PAL_ACCEL(DEG_PER_SEC_SQ(80)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
        }
        break;
    case SEEKER_IS_THROWN:
        gravity_get_dir_at_object(object,scratch,0);
        vec_scale_to_length(scratch,scratch,4.0f);
        FastVecAdd(front,object->position,scratch);
        vec_scale_to_length(scratch,scratch,-1.0f);
        FastVecAdd(back,object->position,scratch);
        if (CollLine(back,front,0,object,0)) {
            if (g_collision_hit.moby!=(int)g_hero.moby) qcopy(object->position,g_collision_hit.point.f);
        }
        hit=GetCollHitMaterial();
        if (hit>0 && hit!=10 && !g_hollow_world) {moby_explode_and_hurt_nearby_pal(object);return;}
        moby_set_state(object,SEEKER_STANDS,-1);
        break;
    }
    if (!g_hollow_world && !g_spherical_world) {
        qcopy(scratch,object->position);
        scratch[2]+=0.5f;
        object->position[2]=coll_probe_ground_height_below(scratch,0,0.5f);
    }
}
