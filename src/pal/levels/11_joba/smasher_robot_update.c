#include "names.h"
/* func_PAL_L11_00450AA8, the PAL copy of func_L11_0044AFC8: the same C, where rename func_L11_0044BD68 becomes func_PAL_L11_00451848; rename func_002A7470 becomes func_PAL_002A7E68; rename func_L02_00333438 becomes func_PAL_L02_00335630; rename func_L01_00321178 becomes func_PAL_L01_00323068; rename func_002B5278 becomes func_PAL_002B5E30; rename func_L11_0044C850 becomes func_PAL_L11_00452330; rename func_002B4FF0 becomes func_PAL_002B5BA8; rename func_L02_00333480 becomes func_PAL_L02_00335678; rename func_002B50E0 becomes func_PAL_002B5C98; rename func_L11_00340500 becomes func_PAL_L11_00342578; rename func_L02_003FC248 becomes func_PAL_L02_004009A0; rename func_L11_0044C4F0 becomes func_PAL_L11_00451FD0. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmasherRobotPalVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0xF7];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x78];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x84];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x240];
    /* 0x480 */ f32 unk_480[4];
    /* 0x490 */ void *unk_490;
    /* 0x494 */ f32 speed;
    /* 0x498 */ u8 pad_498[0x14];
    /* 0x4AC */ f32 unk_4AC;
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ u8 pad_4B4[0x16];
    /* 0x4CA */ s16 unk_4CA;
    /* 0x4CC */ s16 unk_4CC;
    /* 0x4CE */ s16 sub_state;
    /* 0x4D0 */ s16 unk_4D0;
    /* 0x4D2 */ s16 unk_4D2;
} SmasherRobotPalVars;

extern int g_enemy_ai_frozen;
typedef int TIAfc8 __attribute__((mode(TI)));
extern void smasher_robot_update_aim_and_init_pal(char *);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern int math_random_int_below(int);
extern void FastVecSub(void *, void *, void *);
extern float vec_get_heading_angle(char *, void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int flag_set_second_pending(char *);
extern int flag_set_first_pending(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern char *arena_get_center_point(int);
extern int arena_is_point_in_polygon(int, void *);
extern void smasher_robot_pick_wander_point(char *, void *);
extern void smasher_robot_start_turn_around(char *);
extern int moby_l01_turn_toward_target_pal(char *, void *);
extern void moby_aim_at_target_offset_pal(char *, void *);
extern int moby_step_at_own_position_factor_pal(char *, float);
extern int moby_step_controller_pal(char *, void *, float);
extern int enemy_aim_at_group_entity_in_cone_b_pal(char *);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int coll_update_controller_pal(char *, void *, void *);
extern float moby_get_anim_value(char *);
extern int coll_test_hit_at_bone(char *, int, float, float, int, float, int, int, int);
extern void gfx_add_draw_callback_first(void (*)(char *), char *);
extern void joba_submit_scene_effect_params(char *);
extern void smasher_robot_advance_arm_history(char *);
extern int coll_check_move_to_point_pal(char *, void *);
extern int moby_dispatch_action_by_kind(char *, void *);
extern void moby_set_anim_type_three_pal(char *, int, int);
extern void smasher_robot_deactivate_pal(char *);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void mat_get_euler_angles(void *, void *);
extern int hero_set_control_motion_and_step(char *, void *);
extern void FastVecScale(void *, void *, float);
extern void get_moby_joint_matrices(char *, int, void *, void *);
extern void moby_rotate_about_point(char *, void *, float, float, float);
extern void euler_rotation_basis(void *, void *);
extern void smasher_robot_finish_frame(char *);

/* Per-frame update of the Joba smasher robot: picks its target, turns and walks toward it per
   state, attacks, and handles the death launch (PAL: 50 Hz timings). */
void smasher_robot_update_pal(Moby *object)
{
    float target[4], direction[4], matrix[16];
    int collision_flags;
    SmasherRobotPalVars *state = object->pvars;
    char *position, *waypoint;
    float angle, difference, distance, frame, scale;
    int result, i;
    float *rotation;
    if (object->state == 1) return;
    if (state->unk_4D2 && !g_enemy_ai_frozen &&
        object->state != 11 && object->state != 10) return;
    smasher_robot_update_aim_and_init_pal(object);
    if (object->state == 1) return;
    if (state->unk_4D2 && !g_enemy_ai_frozen) return;
    if (state->unk_4CA == 0) {
        *(int *)&state->unk_490 = 0;
        if (object->behavior == 4) {
            moby_set_state(object, 4, 2);
            if (math_random_int_below(2)) {
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8);
            } else if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8);
        }
    }
    if (state->unk_490) *(TIAfc8 *)target = *(TIAfc8 *)(((char *)state->unk_490) + 0x10);
    else *(TIAfc8 *)target = *(TIAfc8 *)&g_hero.motion;
    if (state->unk_4D2) {
        FastVecSub(direction, target, object->position);
        position = object->position;
        difference = vec_get_heading_angle(object, direction, state->unk_230);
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
            object->unk_BC = 0;
            moby_set_controller_speed_limits(object, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
            smasher_robot_pick_wander_point(object, arena_get_center_point((int)object->parent));
            object->state_time = 10000;
        }
        if (object->unk_BC == 1 && object->state_time > 250) {
            switch (math_random_int_below(5)) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object,2,0,8); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object,3,0,8); break;
            case 2: if (object->next_seq != 4) anim_start_blended_pal(object,4,0,8); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object,6,0,8); break;
            case 4: if (object->next_seq != 7) anim_start_blended_pal(object,7,0,8); break;
            }
            object->state_time = math_random_int_below(83);
        }
        if (state->unk_4CA) {
            moby_set_state(object,5,4);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object,1,0,8);
            } else if (object->next_seq != 5) anim_start_blended_pal(object,5,0,8);
        }
        if (difference > 2.792527198791504f) smasher_robot_start_turn_around(object);
        waypoint = (char *)state + 0x470;
        if (object->unk_BC == 0 && vec_distance_xy(position, waypoint) < 0.5f) object->unk_BC = 1;
        else if (state->unk_4D2) moby_aim_at_target_offset_pal(object,waypoint);
        else moby_l01_turn_toward_target_pal(object,waypoint);
    }
    switch (object->state) {
    case 3:
        if (flag_set_first_pending(object)) {
            object->unk_BC = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object,2,0,0);
            object->state_time = 0;
        }
        if (object->unk_BC == 0 && state->unk_4D0 < object->state_time) {
            if (object->next_seq != 10) anim_start_blended_pal(object,10,0,8);
            object->unk_BC = 1;
        } else if (object->unk_BC == 1) {
            if (arena_is_point_in_polygon((int)object->parent,position)) moby_set_state(object,4,2);
            moby_l01_turn_toward_target_pal(object,arena_get_center_point((int)object->parent));
        }
        break;
    case 5:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object,7,-1);
        break;
    case 6:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 9) anim_start_blended_pal(object,9,0,8);
            moby_set_controller_speed_limits(object,0.0064000003f,0.16000001f,0.010053098f,1.0053098f);
        }
        moby_step_at_own_position_factor_pal(object,angle);
        if (object->anim_flags&MOBY_ANIM_ENDED) moby_set_state(object,state->unk_4CC,state->sub_state);
        break;
    case 7:
        if (flag_set_first_pending(object)) {
            if (object->next_seq!=10) anim_start_blended_pal(object,10,0,12);
        }
        if (object->seq==8 && distance>15.0f) {
            if (object->next_seq!=10) anim_start_blended_pal(object,10,0,3);
            moby_set_controller_speed_limits(object,0.0064000003f,0.16000001f,0.0016755164f,0.12566373f);
        } else if (object->seq==10 && distance<7.0f) {
            if (object->next_seq!=8) anim_start_blended_pal(object,8,0,3);
            moby_set_controller_speed_limits(object,0.0064000003f,0.040000003f,0.0016755164f,0.12566373f);
        }
        if (distance<2.8f && difference<0.3839724659919739f) {
            moby_set_state(object,8,-1);
            if (object->next_seq!=11) anim_start_blended_pal(object,11,4,2);
            state->unk_4B0=0;
        } else if (distance>2.8f) {
            if (state->unk_4D2) moby_aim_at_target_offset_pal(object,target);
            else if (!enemy_aim_at_group_entity_in_cone_b_pal(object)) moby_turn_toward_target_and_step_pal(object,target,state->speed);
        } else {
            if (state->unk_4D2) {
                FastVecSub(direction,target,position);
                coll_update_controller_pal(object,position,direction);
            } else moby_step_controller_pal(object,position,angle);
        }
        if (difference>2.792527198791504f) smasher_robot_start_turn_around(object);
        break;
    case 8:
        if (object->anim_flags&MOBY_ANIM_ENDED) {
            state->unk_4AC=8.0f;
            if (g_hero.damage_source_moby==object) {
                moby_set_state(object,9,-1);
                if (object->next_seq!=12) anim_start_blended_pal(object,12,0,6);
            } else moby_set_state(object,7,-1);
        }
        frame=moby_get_anim_value(object);
        if (object->seq==11) {
            if (19.0f<=frame && frame<=25.0f) {
                coll_test_hit_at_bone(object,0,0.35f,(float)state->unk_34,0x10001,1.0f,0,1,0);
                coll_test_hit_at_bone(object,1,0.15f,(float)state->unk_34,0x10001,1.0f,0,1,0);
                coll_test_hit_at_bone(object,2,0.15f,(float)state->unk_34,0x10001,1.0f,0,1,0);
            }
        }
        if (object->seq==11 && 17.0f<=frame && frame<=25.0f) {
            gfx_add_draw_callback_first(joba_submit_scene_effect_params,object);
            smasher_robot_advance_arm_history(object);
            state->unk_4AC=25.0f;
        }
        if (state->unk_4D2) coll_check_move_to_point_pal(object,target);
        else moby_step_controller_pal(object,position,angle);
        break;
    case 9:
        if (object->anim_flags&MOBY_ANIM_ENDED) moby_set_state(object,7,-1);
        break;
    case 10:
        result=moby_dispatch_action_by_kind(object,(char *)state+0x50);
        if (object->seq==15) {
            if (!math_random_int_below(30) || (result&1)) {
                if (moby_get_anim_value(object)<15.0f && state->unk_4D2 && !math_random_int_below(2)) moby_set_state(object,11,-1);
                else {moby_set_anim_type_three_pal(object,0,-1); smasher_robot_deactivate_pal(object);}
            }
        } else if (result&2) moby_set_state(object,7,4);
        break;
    case 11:
        if (flag_set_first_pending(object)) {
            FastVecSub((char *)state+0x1A0,arena_get_center_point((int)object->parent),position);
            state->unk_1A8=0;
            scale=math_random_float_range(3.0f,5.0f);
            vec_scale_to_length((char *)state+0x1A0,(char *)state+0x1A0,scale*0.020000001f);
            if (object->next_seq!=17) anim_start_blended_pal(object,17,0,25);
            state->unk_4D2=0;
            rotation = state->unk_480;
            for (i = 0; i < 3; i++) {
                rotation[i] = math_random_float_range(240.0f,720.0f)*0.0003490659f;
                qcopy((char *)matrix + i * 16, (char *)object + 0xC0 + i * 16);
            }
            mat_get_euler_angles(matrix,object->rot);
            object->flags&=~MOBY_IS_TARGET;
        }
        *(float *)&state->unk_1A8-=state->unk_12C;
        hero_set_control_motion_and_step(object,(char *)state+0x1A0);
        FastVecScale(state->unk_480,state->unk_480,0.98f);
        scale=object->scale*0.0009765625f;
        collision_flags=6;
        get_moby_joint_matrices(object,1,&collision_flags,matrix);
        FastVecScale(direction,matrix+12,scale);
        moby_rotate_about_point(object,direction,state->unk_480[0],state->unk_480[1],state->unk_480[2]);
        euler_rotation_basis(object->rot_rows,object->rot);
        if (object->position[2]<*(float *)(arena_get_center_point((int)object->parent)+8)+5.0f ||
            !math_random_int_below(450) || object->state_time>300) {
            moby_set_anim_type_three_pal(object,0,-1); smasher_robot_deactivate_pal(object);
        }
        break;
    }
    smasher_robot_finish_frame(object);
}
