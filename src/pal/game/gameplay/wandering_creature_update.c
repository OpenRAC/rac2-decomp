#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "structs/hero.h"
#include "structs/collision.h"
/* wandering_creature_update_pal, the PAL copy of wandering_creature_update: the same C at 50 Hz, where
 * the math_random_int_range timers take the scale, anim_start_blended_pal's last argument
 * 10 becomes 8 and the speeds and turn rates change.
 * It has its own unit for its jump table and -frac2-hazard-labels,
 * without which it does not match.
 *
 * MobySpringTurn is void (see creature_update_target_seeking.c). With a float declaration the
 * call sets F0, which ends the F12 copy's dependence on the later calls, and
 * sched2 issues that copy after F14/F15, A0 and A1.
 * The arguments interleave by bank; each bank keeps its order. */
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WanderingCreatureVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 turn_velocity;
    /* 0x5C */ u8 pad_5C[0x14];
    /* 0x70 */ s32 timer;
} WanderingCreatureVars;

extern CollisionHit g_collision_hit;
extern Moby *g_turret_target_moby;
extern int g_spherical_world, g_hollow_world;
extern void explosion_effect_update_pal(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void MobySpringTurn(float,void *,void *,float,float,float);

/* Wandering creature AI: picks a state (idle, walk, run, flee), steers along the ground and
 * explodes when it falls or is hit (PAL: 50 Hz timings). */
void wandering_creature_update_pal(Moby *object)
{
    float dest[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    union { float matrix[16]; struct { float vector[4]; float far[4]; float near[4]; } v; } work __attribute__((aligned(16)));
    WanderingCreatureVars *state = object->pvars;
    float r;
    float angle;
    char *position;
    float *saved;
    int hit;

    if (object->state && g_turret_target_moby) {
        copy_matrix_rotation(work.matrix,object->rot_rows);
        mat_get_euler_angles(work.matrix,dest);
        moby_transform_point_and_rotation_by_parent(object,g_turret_target_moby,object->position,dest,object->position,temp);
        euler_rotation_basis(object->rot_rows,temp);
        qcopy(object->rot,temp);
    }
    if (moby_get_hit(object,0x4010000,0)) explosion_effect_update_pal(object);
    fast_arc_tan(object->position[0]-g_hero.motion.pos[0],object->position[1]-g_hero.motion.pos[1]);
    part_queue_ground_shadow(object,0.5f);
    switch (object->state) {
    case 0:
        moby_set_state(object,1,-1);
        break;
    case 1:
        if (object->anim_flags&2) {
            r=math_random_float_range(0,100);
            if (r>=0 && r<20) anim_start_blended_pal(object,0,0,8);
            if (r>=20 && r<50) anim_start_blended_pal(object,4,0,8);
            if (r>=50 && r<100) anim_start_blended_pal(object,1,0,8);
        }
        if (vec_distance_xy(object->position,g_hero.motion.pos)<2 && !g_hollow_world && !g_spherical_world) {
            moby_set_state(object,2,-1);
            anim_start_blended_pal(object,2,0,8);
            object->anim_speed=0.75f;
        }
        if (fast_dec_word_timer(&state->timer)) {
            if (g_hollow_world) return;
            if (!g_spherical_world) {
                if (math_random_int_below(2)) {
                    moby_set_state(object,5,-1);
                    state->timer=PAL_FRAMES(math_random_int_range(400,600));
                    anim_start_blended_pal(object,2,0,8);
                    object->anim_speed=0.75f;
                } else {
                    moby_set_state(object,6,-1);
                    state->timer=PAL_FRAMES(math_random_int_range(180,360));
                    anim_start_blended_pal(object,3,0,8);
                }
            }
        }
        break;
    case 6:
        if (object->anim_flags&2) anim_start_blended_pal(object,3,0,8);
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(object,1,-1);
            state->timer=PAL_FRAMES(math_random_int_range(120,600));
            anim_start_blended_pal(object,math_random_int_below(2),0,8);
        }
        break;
    case 5:
        if (object->anim_flags&2) {
            anim_start_blended_pal(object,2,0,8);
            object->anim_speed=0.75f;
        }
        position=object->position;
        if (vec_distance_xy(position,g_hero.motion.pos)<2) {
            moby_set_state(object,2,-1);
            object->anim_speed=0.1f;
            anim_start_blended_pal(object,2,0,8);
        }
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(object,1,-1);
            state->timer=PAL_FRAMES(math_random_int_range(400,600));
        }
        angle=FastAddRotations(object->rot[2],math_random_float_range(-30,30)*DEG(1));
        MobySpringTurn(angle,object,&state->turn_velocity,PAL_ACCEL(DEG_PER_SEC_SQ(30)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
        vec_scale_to_length(temp,object->rot_rows,PAL_SPEED(PER_SEC_SQ(15)));
        FastVecAdd(dest,position,temp);
        saved=work.matrix;
        qcopy_nc(saved,position);
        if (moby_move_over_ground(object,position,dest,0.1f,0.7f,0.25f,DEG(30),2)) {
            if (coll_test_point(position,1,object,0.5f) && g_collision_hit.moby) qcopy(position,saved);
        } else {
            angle=FastAddRotations(object->rot[2],math_random_float_range(20,135)*DEG(1));
            MobySpringTurn(angle,object,&state->turn_velocity,PAL_ACCEL(DEG_PER_SEC_SQ(10)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
        }
        break;
    case 2:
        position=object->position;
        if (vec_distance_xy(position,g_hero.motion.pos)<2) {
            angle=FastAddRotations(object->rot[2],math_random_float_range(-30,30)*DEG(1));
            MobySpringTurn(angle,object,&state->turn_velocity,PAL_ACCEL(DEG_PER_SEC_SQ(30)),PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
            vec_scale_to_length(temp,object->rot_rows,PAL_SPEED(PER_SEC_SQ(15)));
            FastVecAdd(dest,position,temp);
            saved=work.matrix;
            qcopy_nc(saved,position);
            if (moby_move_over_ground(object,position,dest,0.5f,0.7f,0.25f,DEG(30),2)) {
                if (coll_test_point(position,1,object,0.5f) && g_collision_hit.moby) qcopy(position,saved);
            } else {
                angle=FastAddRotations(object->rot[2],math_random_float_range(-90,-10)*DEG(1));
                MobySpringTurn(angle,object,&state->turn_velocity,8.377582e-05f,PAL_ACCEL(DEG_PER_SEC_SQ(90)),PAL_SPEED(PER_SEC(DEG(45))));
            }
        } else {
            object->anim_speed=1;
            moby_set_state(object,1,-1);
        }
        break;
    case 4:
        gravity_get_dir_at_object(object,work.matrix,0);
        vec_scale_to_length(work.matrix,work.matrix,4);
        FastVecAdd(work.v.far,object->position,work.matrix);
        vec_scale_to_length(work.matrix,work.matrix,-1);
        FastVecAdd(work.v.near,object->position,work.matrix);
        if (CollLine(work.v.near,work.v.far,0,object,0)) {
            if (g_collision_hit.moby!=g_hero.moby) qcopy(object->position,g_collision_hit.point.f);
        }
        hit=GetCollHitMaterial();
        if (hit>0 && hit!=10 && !g_hollow_world) {explosion_effect_update_pal(object);return;}
        moby_set_state(object,0,-1);
        break;
    case 3:
        break;
    }
    if (!g_hollow_world && !g_spherical_world) {
        qcopy(work.matrix,object->position);
        work.matrix[2]+=0.5f;
        object->position[2]=coll_probe_ground_height_below(work.matrix,0,0.5f);
    }
}
