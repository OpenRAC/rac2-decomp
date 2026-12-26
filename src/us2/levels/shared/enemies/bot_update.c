#include "names.h"
/* func_US2_L03_003C31F8, the USA v2.00 copy of func_L03_003C1BF0: the same C, where rename func_00288E18 becomes func_US2_00289840; rename func_002AEB60 becomes func_US2_002AF9C8. */
/* Per-frame state machine for the L03/L14 moby with class switch 0x940/0x964 (states 1..22).
   Own unit: -G8 globals, the hazard-nop branch label and -malign-loops=2 for the store group. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/bot.h"
#include "structs/hero.h"
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } MotionVector;
typedef struct {
    u8 reserved00[0x18]; u8 enabled, count, kind; u8 reserved1B[0x65]; u8 payload[1];
} DispatchContext;
extern u16 g_bot_voice_played_first[], g_bot_voice_played_second[], g_bot_voice_played_third[];
extern u16 g_bot_flag_reset_first[], g_bot_state_id[], g_timed_effect_id[];
extern int g_bot_voice_counter[];
extern int g_frame_l03_counter MACRO_ADDR;
extern u8 *g_moby_record_base MACRO_ADDR;
extern u8 *g_moby_record_end MACRO_ADDR;
extern u8 *g_collision_hit_result[];
extern float g_bot_move_speed __attribute__((sda));
extern float g_bot_chase_distance __attribute__((sda));
extern float g_bot_speed_limit_a __attribute__((sda));
extern float g_bot_turn_limit_a __attribute__((sda));
extern float g_bot_speed_limit_b __attribute__((sda));
extern float g_bot_turn_limit_b __attribute__((sda));
extern void UpdateCommandedMoby(u8 *);
extern int flag_set_second_pending(u8 *);
extern int flag_set_first_pending(u8 *);
extern int flag_is_third_pending_set(u8 *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern u32 moby_dispatch_action_by_kind(void *, DispatchContext *);
extern void moby_set_state(u8 *, s32, s32);
extern int subtitle_request_voice_line_us2(int, int);
extern int math_random_int_below(int);
extern void anim_start_blended(u8 *, int, int, int);
extern void moby_push_toward_target(u8 *, void *);
extern void moby_turn_toward_move_direction(u8 *);
extern void bot_update_head_tilt(u8 *);
extern void moby_aim_body_toward_point(u8 *, void *);
extern float vec_distance_xy(void *, void *);
extern int route_check_points(u32, void *, void *);
extern float math_step_int_toward_target(int *, int, int);
extern int bot_move_toward_waypoint(u8 *, int, int);
extern int moby_count_teammates_by_side(u8 *, float *);
extern float FastCos(float), FastSin(float), fast_arc_tan(float, float);
extern float FastAddRotations(float, float), fast_subtract_rotations(float, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float), matrix_mul_vec3(void *, void *, void *);
extern int moby_start_effect_from_entry(int, float);
extern int fast_dec_word_timer(void *);
extern int group_is_nearest_to_target(u8 *, u8 *);
extern u32 moby_get_count_in_state_two(u8 *);
extern void moby_decrement_count_and_finish(u8 *, u32);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);
extern void DeleteMoby(void *);
extern u8 *moby_find_nearest_tilt_target(u8 *);
extern void entity_stun_in_front(u8 *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int math_is_value_within_step_us2(char *, float);
extern int coll_test_hit_at_bone(float, float, float, void *, int, int, int, int, int);
extern float moby_get_anim_value(char *);
extern float vec_step_toward_target_limited(void *, void *, float);
extern void route_set_node_enabled_flag(u32, u8 *, s32);
extern int group_is_state_word_matching(u8 *);
extern u32 moby_check_against_stored_value(u8 *, u8 *);
extern void moby_place_held_object(void *);
extern void vec_clamp_length(float *, float);
extern void moby_set_height_offset(u8 *, float), moby_set_flag_bit(u8 *, int);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern float coll_probe_ground_height_below(u8 *, int, float);
extern int route_check_object_points(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void bot_update_timers_and_path(u8 *), func_002A677C(u8 *);
extern int moby_step_at_own_position(char *);

void bot_update_us2(Moby *moby)
{
    MotionVector point, other, delta;
    BotVars *vars = moby->pvars;
    u8 *target, *parent, *member, *pos, *mtx, *rot;
    u32 dispatch;
    int type, code, i, entered;
    float heading, turn, distance, floor, height;
    UpdateCommandedMoby(moby);
    switch (moby->behavior) {
    case 0:
        break;
    case 1:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, g_bot_speed_limit_b * 0.00027777778f, g_bot_turn_limit_b * 0.016666668f,
                          0.0034906589426100254f, 0.10471977293491364f);
            vars->move.braking = 0.0016666667f;
            vars->move.arrive_distance = g_bot_move_speed;
        }
        break;
    case 2:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, g_bot_speed_limit_a * 0.00027777778f, g_bot_turn_limit_a * 0.016666668f,
                          0.006981317885220051f, 0.20943954586982727f);
            (vars->move.arrive_distance) = 0.0f; (vars->move.braking) = 0.0055555557f;
        }
        break;
    case 3:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, g_bot_speed_limit_b * 0.00027777778f, g_bot_turn_limit_b * 0.016666668f,
                          0.006981317885220051f, 0.20943954586982727f);
            (vars->move.braking) = 0.0055555557f; (vars->move.arrive_distance) = 0.1f;
        }
        break;
    case 4:
        moby_set_controller_speed_limits(moby, g_bot_speed_limit_b * 0.00027777778f, g_bot_turn_limit_b * 0.016666668f,
                      0.0034906589426100254f, 0.10471977293491364f);
        (vars->move.braking) = 0.0016666667f; (vars->move.arrive_distance) = 0.4f;
        break;
    case 5:
        moby_set_controller_speed_limits(moby, g_bot_speed_limit_b * 0.00027777778f, g_bot_turn_limit_b * 0.016666668f,
                      0.0034906589426100254f, 0.10471977293491364f);
        (vars->move.braking) = 0.0016666667f; (vars->move.arrive_distance) = 0.05f;
        break;
    case 6:
        moby_set_controller_speed_limits(moby, g_bot_speed_limit_b * 0.00027777778f, g_bot_turn_limit_b * 0.016666668f,
                      0.006981317885220051f, 0.20943954586982727f);
        (vars->move.braking) = 0.005f; (vars->move.arrive_distance) = 0.05f;
        break;
    case 8:
        dispatch = moby_dispatch_action_by_kind(moby, (DispatchContext *)&vars->reaction);
        if (dispatch & 1) { DeleteMoby(moby); return; }
        if (dispatch & 2) moby_set_state(moby, 2, 0);
        break;
    }
    {
        switch (moby->state) {
        case 1:
            if (flag_is_third_pending_set(vars->leader)) {
                type = moby->oclass;
                switch (type) {
                case 0x940:
                    if (g_bot_voice_played_first[0] == 0) subtitle_request_voice_line_us2(0x9CF, 0x26);
                    break;
                case 0x93C:
                    if (g_bot_voice_played_second[0] == 0) subtitle_request_voice_line_us2(0x9D1, 0x28);
                    break;
                case 0xA59:
                    if (g_bot_voice_played_third[0] == 0) subtitle_request_voice_line_us2(0xA08, 0x5F);
                    break;
                case 0x964:
                default:
                    if (g_bot_voice_counter[0] >= 0) subtitle_request_voice_line_us2(0x9D2, 0x29);
                    break;
                }
                moby_set_state(moby, 4, 1);
            }
            break;
        case 2:
            if (g_hero.moby_ahead == moby || g_hero.coll_hit_moby == moby)
                moby_push_toward_target(moby, &g_hero.motion);
            moby_turn_toward_move_direction(moby);
            if (moby->in_view) bot_update_head_tilt(moby);
            break;
        case 4:
            if (flag_set_first_pending(moby)) {
                if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 15);
                (vars->dodge_chance) = 2; qzero(vars->move.velocity);
            }
            if (g_hero.moby_ahead == moby || g_hero.coll_hit_moby == moby)
                moby_push_toward_target(moby, &g_hero.motion);
            moby_turn_toward_move_direction(moby);
            distance = vec_distance_xy(moby->position, g_hero.motion.pos);
            if (g_bot_chase_distance < distance && route_check_points((u32)(vars->route), moby->position, &g_hero.motion)) {
                moby_set_state(moby, 3, -1);
                if (moby->next_seq != 2) anim_start_blended(moby, 2, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[2]) + 0x10))), 10);
            } else {
                if (moby->in_view && moby->seq != 1) {
                    if ((vars->dodge_chance) < 5) moby_aim_body_toward_point(moby, (g_hero.motion.body_center));
                    else bot_update_head_tilt(moby);
                }
            }
            if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->seq == moby->next_seq) {
                if (moby->seq == 1)
                    anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 15);
                else if (!math_random_int_below((vars->dodge_chance))) {
                    math_step_int_toward_target((int *)&vars->dodge_chance, 10, 1);
                    if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 15);
                }
            }
            break;
        case 3:
            if (!bot_move_toward_waypoint(moby, (int)(&g_hero.motion), 1) || (vars->move.target_distance) < g_bot_move_speed ||
                ((vars->move.blocked_frames) > 60 && (vars->move.target_distance) < g_bot_chase_distance)) {
                moby_set_state(moby, 4, -1);
                if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 10);
            }
            if ((g_frame_l03_counter & 15) == (((int)moby >> 8) & 15))
                (vars->side) = moby_count_teammates_by_side(moby, (&g_hero.motion));
            break;
        case 5:
            if (flag_set_first_pending(moby)) {
                if (moby->next_seq != 2) anim_start_blended(moby, 2, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[2]) + 0x10))), 20);
                (vars->move.arrive_distance) = 0.1f;
            }
            point.f[0] = FastCos((vars->dodge_yaw)); point.f[1] = FastSin((vars->dodge_yaw)); point.f[2] = 0;
            FastVecAdd(&point, &point, moby->position);
            bot_move_toward_waypoint(moby, (int)&point, 1);
            if (moby->state_time >= 61) {
                (vars->move.arrive_distance) = g_bot_move_speed;
                moby_set_state(moby, 4, 1);
                if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 10);
            }
            break;
        case 6:
        case 8:
            if (flag_set_first_pending(moby)) {
                if (moby->state == 8) { if (moby->next_seq != 7) anim_start_blended(moby, 7, 0, 20); }
                else if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 20);
            }
            moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1])));
            if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, 4, -1);
            break;

        case 7:
            if (flag_set_first_pending(moby)) (vars->move.arrive_distance) = 0.1f;
            if (vec_distance_xy(moby->position, vars->goal) > (vars->move.arrive_distance)) {
                bot_move_toward_waypoint(moby, (int)vars->goal, 0);
                if (moby->next_seq != 2) anim_start_blended(moby, 2, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[2]) + 0x10))), 20);
            } else if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 20);
            if (fast_dec_word_timer(&vars->wait_timer)) moby_set_state(moby, 4, -1);
            break;
        case 12:
            bot_move_toward_waypoint(moby, (int)vars->goal, 0);
            if ((g_frame_l03_counter & 3) == (((int)moby >> 8) & 3))
                (vars->move.radius) = group_is_nearest_to_target(moby, vars->goal) ? 0.11f : 0.15f;
            if (!moby_get_count_in_state_two(vars->work_place)) {
                moby_set_state(moby, 4, 1);
                if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 10);
            } else if ((vars->move.target_distance) < (vars->move.arrive_distance)) moby_set_state(moby, 13, -1);
            break;
        case 13:
            if (flag_set_first_pending(moby)) {
                moby_decrement_count_and_finish(vars->work_place, (u32)moby); (vars->move.walk_angle) = 0.174532949924469f;
                vec_transform_by_object_or_given((char *)(vars->work_place), vars->move.velocity, vars->move.velocity, 0);
                (vars->move.velocity[1]) = 0;
                matrix_mul_vec3(vars->move.velocity, vars->move.velocity, vars->work_place->rot_rows); (vars->move.radius) = 0;
            }
            bot_move_toward_waypoint(moby, (int)vars->work_place->position, 0);
            if (vec_distance_xy(moby->position, vars->work_place->position) < 0.1f) { DeleteMoby(moby); return; }
            break;
        case 9:
            if ((g_frame_l03_counter & 7) == (((int)moby >> 8) & 7)) (vars->work_place) = moby_find_nearest_tilt_target(moby);
            parent = vars->move.wall_moby;
            if (parent) {
                if (vars->move.ground_moby && vars->move.ground_moby->oclass == 0x97A) heading = (moby->rot[2]);
                else {
                    heading = fast_arc_tan(*(float *)(parent + 0x10) - (moby->position[0]), *(float *)(parent + 0x14) - (moby->position[1]));
                    turn = fast_subtract_rotations(heading, (moby->rot[2]));
                    heading = FastAddRotations(turn < 0.0f ? -1.5707963705062866f : 1.5707963705062866f, (moby->rot[2]));
                }
                entity_stun_in_front(moby, heading);
            }
            target = vars->work_place;
            if (!target) {
                moby_set_state(moby, 11, -1);
                if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 20);
                break;
            }
            bot_move_toward_waypoint(moby, (int)(target + 0x10), 0);
            if ((g_frame_l03_counter & 3) == (((int)moby >> 8) & 3)) {
                qcopy(&point, moby->position); point.f[2] += 0.2f;
                vec_scale_to_length(&other, moby->rot_rows, 0.3330000042915344f);
                FastVecAdd(&other, &other, moby->position); other.f[2] += 0.2f;
                if (CollLine(&point, &other, 0, moby, 0) && g_collision_hit_result[0] == vars->work_place) {
                    moby_set_state(moby, 10, -1);
                    if (moby->next_seq != 4) anim_start_blended(moby, 4, 0, 10);
                }
            }
            break;
        case 10:
            if (math_is_value_within_step_us2((char *)moby, 14.0f))
                coll_test_hit_at_bone(0.3330000042915344f, 4.0f, 1.0f, moby, 1, 0x10000, 0, 1, 0);
            else if (moby->anim_flags & MOBY_ANIM_ENDED) {
                vars->work_place = moby_find_nearest_tilt_target(moby);
                if (vars->work_place) {
                    moby_set_state(moby, 9, -1);
                    if (moby->next_seq != 3) anim_start_blended(moby, 3, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[3]) + 0x10))), 10);
                } else {
                    moby_set_state(moby, 11, -1);
                    if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 10);
                }
            }
            break;
        case 11:
            if ((g_frame_l03_counter & 7) == (((int)moby >> 8) & 7)) (vars->work_place) = moby_find_nearest_tilt_target(moby);
            bot_update_head_tilt(moby);
            if (vars->work_place) {
                moby_set_state(moby, 9, -1);
                if (moby->next_seq != 3) anim_start_blended(moby, 3, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[3]) + 0x10))), 20);
            } else if (moby->state_time >= 301) {
                moby_set_state(moby, 4, 1);
                if (moby->next_seq) anim_start_blended(moby, 0, math_random_int_below((*(u8 *)(((u8 *)moby->pclass->seqs[0]) + 0x10))), 20);
            }
            break;
        case 14:
            bot_move_toward_waypoint(moby, (int)vars->goal, 0);
            if (flag_set_first_pending(moby)) g_bot_flag_reset_first[0] = -1;
            if (vars->move.wall_moby) entity_stun_in_front(moby, FastAddRotations((moby->rot[2]), 3.141592741012573f));
            if ((vars->move.result) & 0x80) moby_set_state(moby, 15, -1);
            break;
        case 15:
            if (flag_set_first_pending(moby)) {
                if (moby->next_seq != 4) anim_start_blended(moby, 4, 0, 10);
                moby->collision = 0;
                FastVecSub(vars->goal, vars->goal, vars->work_place->position);
                vec_transform_by_object_or_given((char *)(vars->work_place), vars->goal, vars->goal, 0);
                (vars->goal[1]) = 0;
                if ((vars->goal[0]) < (vars->goal[1])) (vars->goal[0]) = -3.8f;
                else (vars->goal[0]) = 3.8f;
                matrix_mul_vec3(vars->goal, vars->goal, vars->work_place->rot_rows);
                FastVecAdd(vars->goal, vars->goal, vars->work_place->position);
            }
            heading = fast_arc_tan(vars->work_place->position[0] - (moby->position[0]), vars->work_place->position[1] - (moby->position[1]));
            moby_start_effect_from_entry((int)moby, heading);
            if (moby_get_anim_value((char *)moby) > 11.0f) vec_step_toward_target_limited(moby->position, vars->goal, 0.13333334f);
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                route_set_node_enabled_flag((vars->route), vars->work_place->position, 1);
                moby_set_state(moby, 16, -1);
                if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 5);
                moby_set_flag_bit(vars->work_place, 1);
            }
            break;
        case 16:
            if (flag_set_first_pending(moby)) (vars->move.ground_moby) = 0;
            if (vec_distance_xy((&g_hero.motion), vars->work_place->position) > 12.0f &&
                !group_is_state_word_matching(moby) && !moby_check_against_stored_value(vars->work_place, (&g_hero.motion)))
                moby_place_held_object(moby);
            break;
        case 17:
            FastVecSub(&point, vars->goal, moby->position);
            vec_clamp_length(point.f, 0.4166666865348816f);
            FastVecAdd(moby->position, moby->position, &point);
            if (moby->seq == moby->next_seq) {
                qcopy(moby->position, vars->goal);
                moby_set_state(moby, 6, 1);
            }
            break;
        case 18:
            bot_move_toward_waypoint(moby, (int)vars->goal, 0);
            if (vars->move.wall_moby) entity_stun_in_front(moby, FastAddRotations((moby->rot[2]), 3.141592741012573f));
            if ((vars->move.result) & 0x80) {
                moby_set_state(moby, 19, -1);
                moby_set_flag_bit(vars->work_place, 1);
            }
            break;
        case 19:
            if (flag_set_first_pending(moby) && moby->next_seq != 4) anim_start_blended(moby, 4, 0, 10);
            moby_start_effect_from_entry((int)moby, fast_arc_tan(vars->work_place->position[0] - (moby->position[0]), vars->work_place->position[1] - (moby->position[1])));
            if (moby->seq == moby->next_seq) {
                if (moby_get_anim_value((char *)moby) >= 10.0f) {
                    moby_transform_joint_to_world((char *)moby, 3, (char *)&point);
                    moby_set_height_offset(vars->work_place, point.f[2] - (moby->position[2]));
                }
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    moby_set_state(moby, 6, 1); moby_set_flag_bit(vars->work_place, 0);
                }
            }
            g_bot_state_id[0] = -1;
            break;
        case 20:
            bot_move_toward_waypoint(moby, (int)vars->goal, 0);
            if (vars->move.wall_moby) entity_stun_in_front(moby, FastAddRotations((moby->rot[2]), 3.141592741012573f));
            if ((vars->move.result) & 0x80) moby_set_state(moby, 21, -1);
            break;
        case 21:
            if (flag_set_first_pending(moby)) {
                if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 10);
                g_timed_effect_id[0] = -1;
            }
            moby_start_effect_from_entry((int)moby, fast_arc_tan(vars->work_place->position[0] - (moby->position[0]), vars->work_place->position[1] - (moby->position[1])));
            if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, 6, 1);
            else if (math_is_value_within_step_us2((char *)moby, 20.0f)) moby_set_flag_bit(vars->work_place, 1);
            break;
        case 22: {
            MotionVector *offset;
            FastVecAdd(moby->position, moby->position, vars->move.velocity);
            qzero_nc(&point); qzero_nc(&other);
            type = moby->oclass;
            height = 0.8f;
            switch (type) {
            case 0x964:
                height = 0.3f;
            case 0x940:
            case 0x93C:
            default:
                do {
                    point.f[2] = height;
                } while (0);
                other.f[2] = height;
                break;
            }
            offset = &other;
            matrix_mul_vec3(&point, &point, moby->rot_rows);
            if ((vars->move.velocity[2]) < 0.0f) {
                (vars->move.velocity[2]) -= (vars->fall_gravity);
                if ((moby->rot[1]) > 0.0f) math_step_value_toward_target(&moby->rot[1], &vars->tilt_velocity, 0, 0.006981317885220051f, 0.006981317885220051f, 0.41887909173965454f);
                else (moby->rot[1]) = fast_subtract_rotations((moby->rot[1]), 0.41887909173965454f);
                if ((moby->position[2]) < (vars->ground_height)) {
                    floor = coll_probe_ground_height_below(moby->position, 0, 0.5f);
                    if ((moby->position[2]) <= floor) {
                        (moby->position[2]) = floor; moby_set_state(moby, 4, 1);
                        for (member = g_moby_record_base; member <= g_moby_record_end; member += 256) {
                            if (*(s16 *)(member + 0xAA) == 0xF2D && route_check_object_points(member, moby->position, moby->position)) {
                                (vars->route) = ((int)member - (int)g_moby_record_base) >> 8;
                                (vars->route_start) = -1; (vars->route_end) = -1;
                            }
                        }
                    }
                }
            } else {
                (vars->move.velocity[2]) -= (vars->unk_394); (moby->rot[1]) = fast_subtract_rotations((moby->rot[1]), 0.41887909173965454f);
            }
            euler_rotation_basis(moby->rot_rows, moby->rot);
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            FastVecSub(&delta, &point, offset);
            FastVecAdd(moby->position, moby->position, &delta);
            break;
        }
        }
    }
    code = moby->state;
    if (code != 22 && code != 1 && code != 15 && code != 16 && ((vars->move.ground_height) < (moby->position[2]) - 0.05f || vars->move.ground_moby)) {
        float zero = 0.0f;
        (moby->rot[0]) = zero; (moby->rot[1]) = zero; moby_step_at_own_position((char *)moby);
    }
    bot_update_timers_and_path(moby);
    func_002A677C(moby);
}
