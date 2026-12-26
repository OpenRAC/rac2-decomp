#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/collision.h"
/* func_L00_00407E38 has its own unit for -frac2-hazard-labels; it is the level
 * copy of func_00332658 (src/game/gameplay/creature_update_target_seeking.c). func_002A7CA0 is void here
 * as it is there; the evidence for that is in that file's header. */
#include "pvars/dark_sheep.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_active_tether_object;
extern int g_hero_locked_flag, g_hero_action_blocked_flag;
extern struct { char pad[0x18]; int surface; int gap; float point[4]; } g_collision_result;
extern void moby_explode_and_hurt_nearby(void *);
extern void *FindBestTargetByReach(void *, float, float, float, float);
extern void MobySpringTurn(float, void *, void *, float, float, float);
extern int CollLine(void *, void *, int, void *, int);


/* Updates a Dark Sheep (moby class 3760): it wanders, chases nearby targets, and is removed if it cannot move. */
void dark_sheep_update(Moby *object)
{
    float end[4], offset[4], scratch[4], front[4], back[4], matrix[4];
    DarkSheepVars *state = object->pvars;
    Moby *target;
    char *position;
    float angle, choice;
    int hit;
    if (object->state && g_active_tether_object) {
        copy_matrix_rotation(scratch,object->rot_rows);
        mat_get_euler_angles(scratch,end);
        moby_transform_point_and_rotation_by_parent(object,g_active_tether_object,object->position,end,object->position,offset);
        euler_rotation_basis(object->rot_rows,offset);
        qcopy(object->rot,offset);
    }
    if (moby_get_hit(object,0x4010000,0)) moby_explode_and_hurt_nearby(object);
    (state->frames)++;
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
            if (choice>=75.0f && choice<100.0f && !g_hero_action_blocked_flag && !g_hero_locked_flag) {
                *(VecQuad *)scratch=*(VecQuad *)object->position;
                state->target=FindBestTargetByReach(scratch,1.5707964897155762f,999.0f,-1.0f,-1.0f);
                if ((char *)state->target) {
                    moby_set_state(object,8,-1);
                    anim_start_blended(object,5,0,1);
                    object->anim_speed=1.7f;
                }
            }
        }
        if (vec_distance_xy(object->position,(g_hero.motion.pos))<2.0f && !g_hero_action_blocked_flag && !g_hero_locked_flag) {
            moby_set_state(object,2,-1);
            anim_start_blended(object,5,0,1);
            object->anim_speed=1.7f;
        }
        if (fast_dec_word_timer(&state->idle_delay)) {
            if (g_hero_action_blocked_flag) return;
            if (!g_hero_locked_flag) {
                if (math_random_int_below(2)) {
                    moby_set_state(object,5,-1);
                    state->idle_delay=math_random_int_range(400,600);
                    anim_start_blended(object,2,0,10);
                } else {
                    moby_set_state(object,6,-1);
                    state->idle_delay=math_random_int_range(180,360);
                    anim_start_blended(object,3,0,10);
                }
            }
        }
        break;
    case 8:
        target=(char *)state->target;
        choice=fast_arc_tan(target->position[0]-object->position[0],target->position[1]-object->position[1]);
        MobySpringTurn(choice,object,&state->turn_velocity,0.00021816618391312659f,0.00043633236782625318f,0.017453296110033989f);
        vec_scale_to_length(offset,object->rot_rows,1.0f/24.0f);
        FastVecAdd(end,object->position,offset);
        if (!moby_move_over_ground(object,object->position,end,0.5f,0.6f,0.25f,0.52359885f,0)) moby_explode_and_hurt_nearby(object);
        break;
    case 6:
        if (object->anim_flags&2) anim_start_blended(object,3,0,10);
        if (fast_dec_word_timer(&state->idle_delay)) {
            moby_set_state(object,1,-1);
            state->idle_delay=math_random_int_range(120,600);
            anim_start_blended(object,math_random_int_below(2),0,10);
        }
        break;
    case 5:
        if (object->anim_flags&2) anim_start_blended(object,2,0,2);
        if (vec_distance_xy(object->position,(g_hero.motion.pos))<2.0f) {
            moby_set_state(object,2,-1);
            anim_start_blended(object,5,0,1);
        }
        if (fast_dec_word_timer(&state->idle_delay)) {
            moby_set_state(object,1,-1);
            state->idle_delay=math_random_int_range(400,600);
        }
        MobySpringTurn(FastAddRotations(object->rot[2],math_random_float_range(-30.0f,30.0f)*0.01745329424738884f),object,&state->turn_velocity,0.00014544412260875106f,0.00043633236782625318f,0.013089972f);
        vec_scale_to_length(offset,object->rot_rows,1.0f/240.0f);
        FastVecAdd(end,object->position,offset);
        if (!moby_move_over_ground(object,object->position,end,0.1f,0.5f,0.25f,0.52359885f,0)) {
            MobySpringTurn(FastAddRotations(object->rot[2],math_random_float_range(20.0f,135.0f)*0.01745329424738884f),object,&state->turn_velocity,0.000048481375415576622f,0.00043633236782625318f,0.013089972f);
        }
        break;
    case 2:
        position=((char *)object->position);
        *(VecQuad *)scratch=*(VecQuad *)object->position;
        state->target=FindBestTargetByReach(scratch,1.5707964897155762f,999.0f,-1.0f,-1.0f);
        target=(char *)state->target;
        if (target) {
            choice=fast_arc_tan(target->position[0]-object->position[0],target->position[1]-object->position[1]);
            MobySpringTurn(choice,object,&state->turn_velocity,0.00021816618391312659f,0.00043633236782625318f,0.017453296110033989f);
            vec_scale_to_length(offset,object->rot_rows,1.0f/24.0f);
            FastVecAdd(end,position,offset);
        }
        if (!moby_move_over_ground(object,position,end,0.5f,0.6f,0.25f,0.52359885f,0)) {
            moby_explode_and_hurt_nearby(object);
        } else if (FastDiffRots(angle,object->rot[2])>0.52359885f) {
            MobySpringTurn(angle,object,&state->turn_velocity,0.00038785100332461298f,0.00043633236782625318f,0.013089972f);
        }
        break;
    case 4:
        moby_forward_position_call(object,scratch,0);
        vec_scale_to_length(scratch,scratch,4.0f);
        FastVecAdd(front,object->position,scratch);
        vec_scale_to_length(scratch,scratch,-1.0f);
        FastVecAdd(back,object->position,scratch);
        if (CollLine(back,front,0,object,0)) {
            if (g_collision_result.surface!=(int)g_hero.moby) qcopy(object->position,g_collision_result.point);
        }
        hit=GetCollHitMaterial();
        if (hit>0 && hit!=10 && !g_hero_action_blocked_flag) {moby_explode_and_hurt_nearby(object);return;}
        moby_set_state(object,1,-1);
        break;
    }
    if (!g_hero_action_blocked_flag && !g_hero_locked_flag) {
        qcopy(scratch,object->position);
        scratch[2]+=0.5f;
        object->position[2]=coll_probe_ground_height_below(scratch,0,0.5f);
    }
}
