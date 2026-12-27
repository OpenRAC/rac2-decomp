#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/render.h"
/* smasher_robot_update_pal, the PAL copy of smasher_robot_update: the same C, where rename smasher_robot_update_aim_and_init becomes smasher_robot_update_aim_and_init_pal; rename anim_start_blended becomes anim_start_blended_pal; rename moby_aim_at_target_offset becomes moby_aim_at_target_offset_pal; rename moby_turn_toward_target_l01 becomes moby_turn_toward_target_l01_pal; rename moby_step_at_own_position_factor becomes moby_step_at_own_position_factor_pal; rename enemy_aim_at_group_entity_in_cone_b becomes enemy_aim_at_group_entity_in_cone_b_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal; rename coll_update_controller becomes coll_update_controller_pal; rename moby_step_controller becomes moby_step_controller_pal; rename coll_check_move_to_point becomes coll_check_move_to_point_pal; rename moby_set_anim_type_three becomes moby_set_anim_type_three_pal; rename smasher_robot_deactivate becomes smasher_robot_deactivate_pal. */
#include "pvars/smasher_robot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_hollow_world_alt;
extern void smasher_robot_update_aim_and_init_pal(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern char *arena_get_center_point(Moby *);
extern int arena_is_point_in_polygon(Moby *, void *);
extern void smasher_robot_pick_wander_point(char *, void *);
extern void smasher_robot_start_turn_around(char *);
extern int moby_turn_toward_target_l01_pal(char *, void *);
extern void moby_aim_at_target_offset_pal(char *, void *);
extern int moby_step_at_own_position_factor_pal(char *, float);
extern int moby_step_controller_pal(char *, void *, float);
extern int enemy_aim_at_group_entity_in_cone_b_pal(char *);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int coll_update_controller_pal(char *, void *, void *);
extern int coll_test_hit_at_bone(char *, int, float, float, int, float, int, int, int);
extern void joba_submit_scene_effect_params(char *);
extern void smasher_robot_advance_arm_history(char *);
extern int coll_check_move_to_point_pal(char *, void *);
extern void moby_set_anim_type_three_pal(char *, int, int);
extern void smasher_robot_deactivate_pal(char *);
extern void smasher_robot_finish_frame(char *);

/* Per-frame update of the Joba smasher robot: picks its target, turns and walks toward it per
   state, attacks, and handles the death launch (PAL: 50 Hz timings). */
void smasher_robot_update_pal(Moby *object)
{
    float target[4], direction[4], matrix[16];
    int collision_flags;
    SmasherRobotVars *state = object->pvars;
    char *position, *waypoint;
    float angle, difference, distance, frame, scale;
    int result, i;
    float *rotation;
    if (object->state == 1) return;
    if (state->can_turn && !g_hollow_world_alt &&
        object->state != SMASHER_IS_THROWN_OUT && object->state != SMASHER_IS_HIT) return;
    smasher_robot_update_aim_and_init_pal(object);
    if (object->state == 1) return;
    if (state->can_turn && !g_hollow_world_alt) return;
    if (state->alert_kind == 0) {
        state->target_moby = 0;
        if (object->behavior == 4) {
            moby_set_state(object, 4, 2);
            if (math_random_int_below(2)) {
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8);
            } else if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8);
        }
    }
    if (state->target_moby) vec_copy(target, (state->target_moby->position));
    else vec_copy(target, &g_hero.motion);
    if (state->can_turn) {
        FastVecSub(direction, target, object->position);
        position = object->position;
        difference = vec_get_heading_angle(object, direction, state->last_target);
        angle = 0.0f;
    } else {
        position = object->position;
        angle = fast_arc_tan(target[0] - object->position[0], target[1] - object->position[1]);
        difference = FastDiffRots(angle, object->rot[2]);
    }
    distance = fast_vec_dist(position, target);
    if (object->behavior == 2) {
        if (flag_set_second_pending(object)) {
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 8);
            object->command = 0;
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            smasher_robot_pick_wander_point(object, arena_get_center_point(object->parent));
            object->state_time = 10000;
        }
        if (object->command == 1 && object->state_time > 250) {
            switch (math_random_int_below(5)) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object,2,0,8); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object,3,0,8); break;
            case 2: if (object->next_seq != 4) anim_start_blended_pal(object,4,0,8); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object,6,0,8); break;
            case 4: if (object->next_seq != 7) anim_start_blended_pal(object,7,0,8); break;
            }
            object->state_time = math_random_int_below(83);
        }
        if (state->alert_kind) {
            moby_set_state(object,SMASHER_PAUSES,4);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object,1,0,8);
            } else if (object->next_seq != 5) anim_start_blended_pal(object,5,0,8);
        }
        if (difference > DEG(160)) smasher_robot_start_turn_around(object);
        waypoint = ((char *)state->goal);
        if (object->command == 0 && vec_distance_xy(position, waypoint) < 0.5f) object->command = 1;
        else if (state->can_turn) moby_aim_at_target_offset_pal(object,waypoint);
        else moby_turn_toward_target_l01_pal(object,waypoint);
    }
    switch (object->state) {
    case SMASHER_STANDS:
        if (flag_set_first_pending(object)) {
            object->command = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object,2,0,0);
            object->state_time = 0;
        }
        if (object->command == 0 && state->wait_frames < object->state_time) {
            if (object->next_seq != 10) anim_start_blended_pal(object,10,0,8);
            object->command = 1;
        } else if (object->command == 1) {
            if (arena_is_point_in_polygon(object->parent,position)) moby_set_state(object,4,2);
            moby_turn_toward_target_l01_pal(object,arena_get_center_point(object->parent));
        }
        break;
    case SMASHER_PAUSES:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object,SMASHER_CHASES,-1);
        break;
    case SMASHER_IS_PUSHED:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 9) anim_start_blended_pal(object,9,0,8);
            moby_set_controller_speed_limits(object,PAL_ACCEL(PER_SEC_SQ(16)),PAL_SPEED(PER_SEC(8)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        }
        moby_step_at_own_position_factor_pal(object,angle);
        if (object->anim_flags&MOBY_ANIM_ENDED) moby_set_state(object,state->last_state,state->sub_state);
        break;
    case SMASHER_CHASES:
        if (flag_set_first_pending(object)) {
            if (object->next_seq!=10) anim_start_blended_pal(object,10,0,12);
        }
        if (object->seq==8 && distance>15.0f) {
            if (object->next_seq!=10) anim_start_blended_pal(object,10,0,3);
            moby_set_controller_speed_limits(object,PAL_ACCEL(PER_SEC_SQ(16)),PAL_SPEED(PER_SEC(8)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
        } else if (object->seq==10 && distance<7.0f) {
            if (object->next_seq!=8) anim_start_blended_pal(object,8,0,3);
            moby_set_controller_speed_limits(object,PAL_ACCEL(PER_SEC_SQ(16)),PAL_SPEED(PER_SEC(2)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
        }
        if (distance<2.8f && difference<DEG(22)) {
            moby_set_state(object,SMASHER_HITS,-1);
            if (object->next_seq!=11) anim_start_blended_pal(object,11,4,2);
            state->trail_count=0;
        } else if (distance>2.8f) {
            if (state->can_turn) moby_aim_at_target_offset_pal(object,target);
            else if (!enemy_aim_at_group_entity_in_cone_b_pal(object)) moby_turn_toward_target_and_step_pal(object,target,state->speed);
        } else {
            if (state->can_turn) {
                FastVecSub(direction,target,position);
                coll_update_controller_pal(object,position,direction);
            } else moby_step_controller_pal(object,position,angle);
        }
        if (difference>DEG(160)) smasher_robot_start_turn_around(object);
        break;
    case SMASHER_HITS:
        if (object->anim_flags&MOBY_ANIM_ENDED) {
            state->turn_degrees=8.0f;
            if (g_hero.damage_source_moby==object) {
                moby_set_state(object,SMASHER_CELEBRATES,-1);
                if (object->next_seq!=12) anim_start_blended_pal(object,12,0,6);
            } else moby_set_state(object,SMASHER_CHASES,-1);
        }
        frame=moby_get_anim_value(object);
        if (object->seq==11) {
            if (19.0f<=frame && frame<=25.0f) {
                coll_test_hit_at_bone(object,0,0.35f,(float)state->info.damage,0x10001,1.0f,0,1,0);
                coll_test_hit_at_bone(object,1,0.15f,(float)state->info.damage,0x10001,1.0f,0,1,0);
                coll_test_hit_at_bone(object,2,0.15f,(float)state->info.damage,0x10001,1.0f,0,1,0);
            }
        }
        if (object->seq==11 && 17.0f<=frame && frame<=25.0f) {
            gfx_add_draw_callback_first(joba_submit_scene_effect_params,object);
            smasher_robot_advance_arm_history(object);
            state->turn_degrees=25.0f;
        }
        if (state->can_turn) coll_check_move_to_point_pal(object,target);
        else moby_step_controller_pal(object,position,angle);
        break;
    case SMASHER_CELEBRATES:
        if (object->anim_flags&MOBY_ANIM_ENDED) moby_set_state(object,SMASHER_CHASES,-1);
        break;
    case SMASHER_IS_HIT:
        result=moby_dispatch_action_by_kind(object,&state->reaction.fade.timer);
        if (object->seq==15) {
            if (!math_random_int_below(30) || (result&1)) {
                if (moby_get_anim_value(object)<15.0f && state->can_turn && !math_random_int_below(2)) moby_set_state(object,SMASHER_IS_THROWN_OUT,-1);
                else {moby_set_anim_type_three_pal(object,0,-1); smasher_robot_deactivate_pal(object);}
            }
        } else if (result&2) moby_set_state(object,SMASHER_CHASES,4);
        break;
    case SMASHER_IS_THROWN_OUT:
        if (flag_set_first_pending(object)) {
            FastVecSub(state->move.velocity,arena_get_center_point(object->parent),position);
            state->move.velocity[2]=0;
            scale=math_random_float_range(3.0f,5.0f);
            vec_scale_to_length(state->move.velocity,state->move.velocity,scale*PAL_SPEED(PER_SEC(1)));
            if (object->next_seq!=17) anim_start_blended_pal(object,17,0,25);
            state->can_turn=0;
            rotation = state->turn_center;
            for (i = 0; i < 3; i++) {
                rotation[i] = math_random_float_range(240.0f,720.0f)*PAL_SPEED(DEG_PER_SEC(1));
                qcopy((char *)matrix + i * 16, (char *)object + 0xC0 + i * 16);
            }
            mat_get_euler_angles(matrix,object->rot);
            object->flags&=~MOBY_IS_TARGET;
        }
        state->move.velocity[2]-=state->move.gravity;
        hero_set_control_motion_and_step(object,state->move.velocity);
        FastVecScale(state->turn_center,state->turn_center,0.98f);
        scale=object->scale*0.0009765625f;
        collision_flags=6;
        get_moby_joint_matrices(object,1,&collision_flags,matrix);
        FastVecScale(direction,matrix+12,scale);
        moby_rotate_about_point(object,direction,state->turn_center[0],state->turn_center[1],state->turn_center[2]);
        euler_rotation_basis(object->rot_rows,object->rot);
        if (object->position[2]<*(float *)(arena_get_center_point(object->parent)+8)+5.0f ||
            !math_random_int_below(450) || object->state_time>300) {
            moby_set_anim_type_three_pal(object,0,-1); smasher_robot_deactivate_pal(object);
        }
        break;
    }
    smasher_robot_finish_frame(object);
}
