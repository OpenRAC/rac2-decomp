#include "names.h"
/* func_00332658 has its own unit for -frac2-hazard-labels: three FP branches
 * target the hazard nop after their compare (+0x198, +0x1E0, +0x228).
 *
 * func_002A7CA0 is void here. Its F0 is the scratch left by its last call: no
 * direct caller, or caller of a function that returns with it live, reads F0 in
 * any retail program (334 call sites, USA), and its definition and wrapper
 * func_002A7E08 compile to the same code either way. The float declaration
 * changes this caller: the call then sets F0, which ends the F12 copy's
 * dependence on the two later calls, and sched2 issues that copy after F14/F15.
 * The arguments interleave by bank; each bank keeps its order. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_turret_target_moby;
extern int g_ground_check_inhibit, g_hero_effect_inhibit;
extern struct { char pad[0x18]; int surface; int gap; float point[4]; } g_collision_hit;
extern void copy_matrix_rotation(void *, void *);
extern void mat_get_euler_angles(void *, void *);
extern int moby_transform_point_and_rotation_by_parent(void *, int, void *, void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void *moby_get_hit(void *, int, int);
extern void moby_explode_and_hurt_nearby(void *);
extern float fast_arc_tan(float, float);
extern void part_queue_ground_shadow(void *, float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern float math_random_float_range(float, float);
extern void *FindBestTargetByReach(void *, float, float, float, float);
extern float vec_distance_xy(void *, void *);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void MobySpringTurn(float, void *, void *, float, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int moby_move_over_ground(void *, void *, void *, float, float, float, float, int);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern void gravity_get_dir_at_object(void *, void *, int);
extern int CollLine(void *, void *, int, void *, int);
extern int GetCollHitMaterial(void);
extern float coll_probe_ground_height_below(void *, int, float);



/* Runs the brain of a small creature that walks, picks a target to chase and attacks up close. It keeps the creature standing on the ground. */
void creature_update_target_seeking(Moby *object)
{
    float end[4], offset[4], scratch[4], front[4], back[4], matrix[4];
    char *state = object->pvars;
    char *target;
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
    if (moby_get_hit(object,0x4010000,0)) moby_explode_and_hurt_nearby(object);
    (*(int *)((u8 *)state + 0x78))++;
    angle=fast_arc_tan(object->position[0]-g_hero.motion.pos[0],object->position[1]-g_hero.motion.pos[1]);
    part_queue_ground_shadow(object,0.5f);
    switch (object->state) {
    case 0:
        moby_set_state(object,1,-1);
        break;
    case 1:
        if (object->anim_flags&2) {
            choice=math_random_float_range(0.0f,100.0f);
            if (choice>=0.0f && choice<25.0f) anim_start_blended(object,0,0,10);
            if (choice>=25.0f && choice<50.0f) anim_start_blended(object,4,0,10);
            if (choice>=50.0f && choice<75.0f) anim_start_blended(object,1,0,10);
            if (choice>=75.0f && choice<100.0f && !g_hero_effect_inhibit && !g_ground_check_inhibit) {
                *(VecQuad *)scratch=*(VecQuad *)object->position;
                *(char **)((u8 *)state + 0x7C)=FindBestTargetByReach(scratch,1.5707964897155762f,999.0f,-1.0f,-1.0f);
                if (*(char **)((u8 *)state + 0x7C)) {
                    moby_set_state(object,8,-1);
                    anim_start_blended(object,5,0,1);
                    object->anim_speed=1.7f;
                }
            }
        }
        if (vec_distance_xy(object->position,(&g_hero.motion))<2.0f && !g_hero_effect_inhibit && !g_ground_check_inhibit) {
            moby_set_state(object,2,-1);
            anim_start_blended(object,5,0,1);
            object->anim_speed=1.7f;
        }
        if (fast_dec_word_timer(state+0x70)) {
            if (g_hero_effect_inhibit) return;
            if (!g_ground_check_inhibit) {
                if (math_random_int_below(2)) {
                    moby_set_state(object,5,-1);
                    *(int *)((u8 *)state + 0x70)=math_random_int_range(400,600);
                    anim_start_blended(object,2,0,10);
                } else {
                    moby_set_state(object,6,-1);
                    *(int *)((u8 *)state + 0x70)=math_random_int_range(180,360);
                    anim_start_blended(object,3,0,10);
                }
            }
        }
        break;
    case 8:
        target=*(char **)((u8 *)state + 0x7C);
        choice=fast_arc_tan(*(float *)((u8 *)target + 0x10)-object->position[0],*(float *)((u8 *)target + 0x14)-object->position[1]);
        MobySpringTurn(choice,object,state+0x58,0.00021816618391312659f,0.00043633236782625318f,0.017453296110033989f);
        vec_scale_to_length(offset,object->rot_rows,1.0f/24.0f);
        FastVecAdd(end,object->position,offset);
        if (!moby_move_over_ground(object,object->position,end,0.5f,0.6f,0.25f,0.52359885f,0)) moby_explode_and_hurt_nearby(object);
        break;
    case 6:
        if (object->anim_flags&2) anim_start_blended(object,3,0,10);
        if (fast_dec_word_timer(state+0x70)) {
            moby_set_state(object,1,-1);
            *(int *)((u8 *)state + 0x70)=math_random_int_range(120,600);
            anim_start_blended(object,math_random_int_below(2),0,10);
        }
        break;
    case 5:
        if (object->anim_flags&2) anim_start_blended(object,2,0,2);
        if (vec_distance_xy(object->position,(&g_hero.motion))<2.0f) {
            moby_set_state(object,2,-1);
            anim_start_blended(object,5,0,1);
        }
        if (fast_dec_word_timer(state+0x70)) {
            moby_set_state(object,1,-1);
            *(int *)((u8 *)state + 0x70)=math_random_int_range(400,600);
        }
        MobySpringTurn(FastAddRotations(object->rot[2],math_random_float_range(-30.0f,30.0f)*0.01745329424738884f),object,state+0x58,0.00014544412260875106f,0.00043633236782625318f,0.013089972f);
        vec_scale_to_length(offset,object->rot_rows,1.0f/240.0f);
        FastVecAdd(end,object->position,offset);
        if (!moby_move_over_ground(object,object->position,end,0.1f,0.5f,0.25f,0.52359885f,0)) {
            MobySpringTurn(FastAddRotations(object->rot[2],math_random_float_range(20.0f,135.0f)*0.01745329424738884f),object,state+0x58,0.000048481375415576622f,0.00043633236782625318f,0.013089972f);
        }
        break;
    case 2:
        position=((char *)object->position);
        *(VecQuad *)scratch=*(VecQuad *)object->position;
        *(char **)((u8 *)state + 0x7C)=FindBestTargetByReach(scratch,1.5707964897155762f,999.0f,-1.0f,-1.0f);
        target=*(char **)((u8 *)state + 0x7C);
        if (target) {
            choice=fast_arc_tan(*(float *)((u8 *)target + 0x10)-object->position[0],*(float *)((u8 *)target + 0x14)-object->position[1]);
            MobySpringTurn(choice,object,state+0x58,0.00021816618391312659f,0.00043633236782625318f,0.017453296110033989f);
            vec_scale_to_length(offset,object->rot_rows,1.0f/24.0f);
            FastVecAdd(end,position,offset);
        }
        if (!moby_move_over_ground(object,position,end,0.5f,0.6f,0.25f,0.52359885f,0)) {
            moby_explode_and_hurt_nearby(object);
        } else if (FastDiffRots(angle,object->rot[2])>0.52359885f) {
            MobySpringTurn(angle,object,state+0x58,0.00038785100332461298f,0.00043633236782625318f,0.013089972f);
        }
        break;
    case 4:
        gravity_get_dir_at_object(object,scratch,0);
        vec_scale_to_length(scratch,scratch,4.0f);
        FastVecAdd(front,object->position,scratch);
        vec_scale_to_length(scratch,scratch,-1.0f);
        FastVecAdd(back,object->position,scratch);
        if (CollLine(back,front,0,object,0)) {
            if (g_collision_hit.surface!=(int)g_hero.moby) qcopy(object->position,g_collision_hit.point);
        }
        hit=GetCollHitMaterial();
        if (hit>0 && hit!=10 && !g_hero_effect_inhibit) {moby_explode_and_hurt_nearby(object);return;}
        moby_set_state(object,1,-1);
        break;
    }
    if (!g_hero_effect_inhibit && !g_ground_check_inhibit) {
        qcopy(scratch,object->position);
        scratch[2]+=0.5f;
        object->position[2]=coll_probe_ground_height_below(scratch,0,0.5f);
    }
}
