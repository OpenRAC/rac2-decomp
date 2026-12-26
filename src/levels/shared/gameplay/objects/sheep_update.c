#include "names.h"
/* func_L00_00402E50 is the level programs' copy of func_00331800
 * (src/game/gameplay/wandering_creature_update.c). It has its own unit for its jump table and
 * -frac2-hazard-labels, without which it does not match.
 *
 * func_002A7CA0 is void (see src/game/gameplay/creature_update_target_seeking.c). With a float
 * declaration the call sets F0, which ends the F12 copy's dependence on the
 * later calls, and sched2 issues that copy after F14/F15, A0 and A1.
 * The arguments interleave by bank; each bank keeps its order. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SheepVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 timer;
} SheepVars;

extern struct { char pad[0x18]; int surface; int gap; float point[4]; } g_collision_result;
extern int g_active_tether_object;
extern int g_hero_locked_flag, g_hero_action_blocked_flag;
extern void copy_matrix_rotation(void *,void *);
extern void mat_get_euler_angles(void *,void *);
extern int moby_transform_point_and_rotation_by_parent(void *,int,void *,void *,void *,void *);
extern void euler_rotation_basis(void *,void *);
extern void *moby_get_hit(void *,int,int);
extern void explosion_effect_update(void *);
extern float fast_arc_tan(float,float);
extern void part_queue_ground_shadow(void *,float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern float math_random_float_range(float,float);
extern float vec_distance_xy(void *,void *);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern float FastAddRotations(float,float);
extern void MobySpringTurn(float,void *,void *,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int moby_move_over_ground(void *,void *,void *,float,float,float,float,int);
extern int coll_test_point(void *,int,void *,float);
extern void moby_forward_position_call(void *,void *,int);
extern int CollLine(void *,void *,int,void *,int);
extern int GetCollHitMaterial(void);
extern float coll_probe_ground_height_below(void *,int,float);


/* Updates a Sheep (moby class 3709): it wanders around, picks a new action now and then, and is removed if it falls into the wrong place. */
void sheep_update(Moby *object)
{
    float dest[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    union { float matrix[16]; struct { float vector[4]; float far[4]; float near[4]; } v; } work __attribute__((aligned(16)));
    SheepVars *state = object->pvars;
    float r;
    float angle;
    char *position;
    float *saved;
    int hit;

    if (object->state && g_active_tether_object) {
        copy_matrix_rotation(work.matrix,object->rot_rows);
        mat_get_euler_angles(work.matrix,dest);
        moby_transform_point_and_rotation_by_parent(object,g_active_tether_object,object->position,dest,object->position,temp);
        euler_rotation_basis(object->rot_rows,temp);
        qcopy(object->rot,temp);
    }
    if (moby_get_hit(object,0x4010000,0)) explosion_effect_update(object);
    fast_arc_tan(object->position[0]-g_hero.motion.pos[0],object->position[1]-g_hero.motion.pos[1]);
    part_queue_ground_shadow(object,0.5f);
    switch (object->state) {
    case 0:
        moby_set_state(object,1,-1);
        break;
    case 1:
        if (object->anim_flags&2) {
            r=math_random_float_range(0,100);
            if (r>=0 && r<20) anim_start_blended(object,0,0,10);
            if (r>=20 && r<50) anim_start_blended(object,4,0,10);
            if (r>=50 && r<100) anim_start_blended(object,1,0,10);
        }
        if (vec_distance_xy(object->position,(&g_hero.motion))<2 && !g_hero_action_blocked_flag && !g_hero_locked_flag) {
            moby_set_state(object,2,-1);
            anim_start_blended(object,2,0,10);
            object->anim_speed=0.75f;
        }
        if (fast_dec_word_timer(&state->timer)) {
            if (g_hero_action_blocked_flag) return;
            if (!g_hero_locked_flag) {
                if (math_random_int_below(2)) {
                    moby_set_state(object,5,-1);
                    state->timer=math_random_int_range(400,600);
                    anim_start_blended(object,2,0,10);
                    object->anim_speed=0.75f;
                } else {
                    moby_set_state(object,6,-1);
                    state->timer=math_random_int_range(180,360);
                    anim_start_blended(object,3,0,10);
                }
            }
        }
        break;
    case 6:
        if (object->anim_flags&2) anim_start_blended(object,3,0,10);
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(object,1,-1);
            state->timer=math_random_int_range(120,600);
            anim_start_blended(object,math_random_int_below(2),0,10);
        }
        break;
    case 5:
        if (object->anim_flags&2) {
            anim_start_blended(object,2,0,10);
            object->anim_speed=0.75f;
        }
        position=object->position;
        if (vec_distance_xy(position,(&g_hero.motion))<2) {
            moby_set_state(object,2,-1);
            object->anim_speed=0.1f;
            anim_start_blended(object,2,0,10);
        }
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(object,1,-1);
            state->timer=math_random_int_range(400,600);
        }
        angle=FastAddRotations(object->rot[2],math_random_float_range(-30,30)*0.017453294f);
        MobySpringTurn(angle,object,(char *)state+0x58,0.00014544412260875106f,0.00043633237f,0.013089972f);
        vec_scale_to_length(temp,object->rot_rows,0.004166667f);
        FastVecAdd(dest,position,temp);
        saved=work.matrix;
        qcopy_nc(saved,position);
        if (moby_move_over_ground(object,position,dest,0.1f,0.7f,0.25f,0.52359885f,2)) {
            if (coll_test_point(position,1,object,0.5f) && g_collision_result.surface) qcopy(position,saved);
        } else {
            angle=FastAddRotations(object->rot[2],math_random_float_range(20,135)*0.017453294f);
            MobySpringTurn(angle,object,(char *)state+0x58,4.848137541557662e-05f,0.00043633237f,0.013089972f);
        }
        break;
    case 2:
        position=object->position;
        if (vec_distance_xy(position,(&g_hero.motion))<2) {
            angle=FastAddRotations(object->rot[2],math_random_float_range(-30,30)*0.017453294f);
            MobySpringTurn(angle,object,(char *)state+0x58,0.00014544412260875106f,0.00043633237f,0.013089972f);
            vec_scale_to_length(temp,object->rot_rows,0.004166667f);
            FastVecAdd(dest,position,temp);
            saved=work.matrix;
            qcopy_nc(saved,position);
            if (moby_move_over_ground(object,position,dest,0.5f,0.7f,0.25f,0.52359885f,2)) {
                if (coll_test_point(position,1,object,0.5f) && g_collision_result.surface) qcopy(position,saved);
            } else {
                angle=FastAddRotations(object->rot[2],math_random_float_range(-90,-10)*0.017453294f);
                MobySpringTurn(angle,object,(char *)state+0x58,5.81776475883089e-05f,0.00043633237f,0.013089972f);
            }
        } else {
            object->anim_speed=1;
            moby_set_state(object,1,-1);
        }
        break;
    case 4:
        moby_forward_position_call(object,work.matrix,0);
        vec_scale_to_length(work.matrix,work.matrix,4);
        FastVecAdd(work.v.far,object->position,work.matrix);
        vec_scale_to_length(work.matrix,work.matrix,-1);
        FastVecAdd(work.v.near,object->position,work.matrix);
        if (CollLine(work.v.near,work.v.far,0,object,0)) {
            if (g_collision_result.surface!=(int)g_hero.moby) qcopy(object->position,g_collision_result.point);
        }
        hit=GetCollHitMaterial();
        if (hit>0 && hit!=10 && !g_hero_action_blocked_flag) {explosion_effect_update(object);return;}
        moby_set_state(object,0,-1);
        break;
    case 3:
        break;
    }
    if (!g_hero_action_blocked_flag && !g_hero_locked_flag) {
        qcopy(work.matrix,object->position);
        work.matrix[2]+=0.5f;
        object->position[2]=coll_probe_ground_height_below(work.matrix,0,0.5f);
    }
}
