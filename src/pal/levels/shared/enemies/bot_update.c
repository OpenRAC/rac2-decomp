#include "names.h"
/* func_PAL_L03_003C5A84, the PAL copy of func_L03_003C1BF0 (L03_002AB5C8-state-g8.c): the same C, where the
   per-frame rates and angles take PAL's 50 Hz values (x 6/5, or x 36/25 for accelerations), the frame
   counts (most of them) and frame tests are scaled ((x * 5 + 2) / 6: 10 -> 8, 15 -> 12, 20 -> 17, 60 -> 50) and the
   callees are PAL's own. Own unit: -G8 globals, the hazard-nop branch label and -malign-loops=2. */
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
extern void update_commanded_moby_pal(u8 *);
extern int flag_set_second_pending(u8 *);
extern int flag_set_first_pending(u8 *);
extern int flag_is_third_pending_set(u8 *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern u32 moby_dispatch_action_by_kind(void *, DispatchContext *);
extern void moby_set_state(u8 *, s32, s32);
extern int subtitle_request_voice_line_pal(int, int);
extern int math_random_int_below(int);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern void moby_push_toward_target_pal(u8 *, void *);
extern void moby_turn_toward_move_direction_pal(u8 *);
extern void bot_update_head_tilt_pal(u8 *);
extern void moby_aim_body_toward_point(u8 *, void *);
extern float vec_distance_xy(void *, void *);
extern int route_check_points(u32, void *, void *);
extern float math_step_int_toward_target(int *, int, int);
extern int bot_move_toward_waypoint_pal(u8 *, int, int);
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
extern int math_is_value_within_step_pal(char *, float);
extern int coll_test_hit_at_bone(float, float, float, void *, int, int, int, int, int);
extern float moby_get_anim_value(char *);
extern float vec_step_toward_target_limited(void *, void *, float);
extern void route_set_node_enabled_flag(u32, u8 *, s32);
extern int group_is_state_word_matching(u8 *);
extern u32 moby_check_against_stored_value(u8 *, u8 *);
extern void moby_place_held_object_pal(void *);
extern void vec_clamp_length(float *, float);
extern void moby_set_height_offset(u8 *, float), moby_set_flag_bit(u8 *, int);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern float coll_probe_ground_height_below(u8 *, int, float);
extern int route_check_object_points(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void bot_update_timers_and_path_pal(u8 *), func_002A677C(u8 *);
extern int moby_step_at_own_position_pal(char *);
#define ANIM_FRAMES(off) (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)object + 0x24) + (off)) + 0x10))

/* Per-frame update for the robot enemies: sets speeds by kind, then runs its state machine (walk, turn, hunt, jump, fall). (PAL: 50 Hz speeds and frame counts) */
void bot_update_pal(Moby *object)
{
    MotionVector point, other, delta;
    BotVars *state = object->pvars;
    u8 *target, *parent, *member, *pos, *mtx, *rot;
    u32 dispatch;
    int type, code, i, entered;
    float heading, turn, distance, floor, height;
    update_commanded_moby_pal(object);
    switch (object->behavior) {
    case 0:
        break;
    case 1:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, g_bot_speed_limit_b * 0.00040000002f, g_bot_turn_limit_b * 0.020000001f,
                          0.005026549f, 0.12566373f);
            state->move.braking = 0.0024f;
            state->move.arrive_distance = g_bot_move_speed;
        }
        break;
    case 2:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, g_bot_speed_limit_a * 0.00040000002f, g_bot_turn_limit_a * 0.020000001f,
                          0.010053098f, 0.25132746f);
            state->move.arrive_distance = 0.0f; state->move.braking = 0.008f;
        }
        break;
    case 3:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, g_bot_speed_limit_b * 0.00040000002f, g_bot_turn_limit_b * 0.020000001f,
                          0.010053098f, 0.25132746f);
            state->move.braking = 0.008f; state->move.arrive_distance = 0.1f;
        }
        break;
    case 4:
        moby_set_controller_speed_limits(object, g_bot_speed_limit_b * 0.00040000002f, g_bot_turn_limit_b * 0.020000001f,
                      0.005026549f, 0.12566373f);
        state->move.braking = 0.0024f; state->move.arrive_distance = 0.4f;
        break;
    case 5:
        moby_set_controller_speed_limits(object, g_bot_speed_limit_b * 0.00040000002f, g_bot_turn_limit_b * 0.020000001f,
                      0.005026549f, 0.12566373f);
        state->move.braking = 0.0024f; state->move.arrive_distance = 0.05f;
        break;
    case 6:
        moby_set_controller_speed_limits(object, g_bot_speed_limit_b * 0.00040000002f, g_bot_turn_limit_b * 0.020000001f,
                      0.010053098f, 0.25132746f);
        state->move.braking = 0.0072000003f; state->move.arrive_distance = 0.05f;
        break;
    case 8:
        dispatch = moby_dispatch_action_by_kind(object, (DispatchContext *)&state->reaction);
        if (dispatch & 1) { DeleteMoby(object); return; }
        if (dispatch & 2) moby_set_state(object, 2, 0);
        break;
    }
    {
        switch (object->state) {
        case 1:
            if (flag_is_third_pending_set(state->leader)) {
                type = object->oclass;
                switch (type) {
                case MOBY_CLASS_BRIDGEBOT:
                    if (g_bot_voice_played_first[0] == 0) subtitle_request_voice_line_pal(0x9CF, 0x26);
                    break;
                case 0x93C /* moby class 2364 */:
                    if (g_bot_voice_played_second[0] == 0) subtitle_request_voice_line_pal(0x9D1, 0x28);
                    break;
                case 0xA59 /* moby class 2649 */:
                    if (g_bot_voice_played_third[0] == 0) subtitle_request_voice_line_pal(0xA08, 0x5F);
                    break;
                case MOBY_CLASS_GADGEBOT:
                default:
                    if (g_bot_voice_counter[0] >= 0) subtitle_request_voice_line_pal(0x9D2, 0x29);
                    break;
                }
                moby_set_state(object, 4, 1);
            }
            break;
        case 2:
            if (g_hero.moby_ahead == object || g_hero.coll_hit_moby == object)
                moby_push_toward_target_pal(object, &g_hero.motion);
            moby_turn_toward_move_direction_pal(object);
            if (object->in_view) bot_update_head_tilt_pal(object);
            break;
        case 4:
            if (flag_set_first_pending(object)) {
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 12);
                state->dodge_chance = 2; qzero(state->move.velocity);
            }
            if (g_hero.moby_ahead == object || g_hero.coll_hit_moby == object)
                moby_push_toward_target_pal(object, &g_hero.motion);
            moby_turn_toward_move_direction_pal(object);
            distance = vec_distance_xy(object->position, g_hero.motion.pos);
            if (g_bot_chase_distance < distance && route_check_points((u32)state->route, object->position, &g_hero.motion)) {
                moby_set_state(object, 3, -1);
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, math_random_int_below(ANIM_FRAMES(0x50)), 8);
            } else {
                if (object->in_view && object->seq != 1) {
                    if (state->dodge_chance < 5) moby_aim_body_toward_point(object, (g_hero.motion.body_center));
                    else bot_update_head_tilt_pal(object);
                }
            }
            if ((object->anim_flags & 2) && object->seq == object->next_seq) {
                if (object->seq == 1)
                    anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 12);
                else if (!math_random_int_below(state->dodge_chance)) {
                    math_step_int_toward_target((int *)&state->dodge_chance, 10, 1);
                    if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 12);
                }
            }
            break;
        case 3:
            if (!bot_move_toward_waypoint_pal(object, (int)(&g_hero.motion), 1) || state->move.target_distance < g_bot_move_speed ||
                (state->move.blocked_frames > 50 && state->move.target_distance < g_bot_chase_distance)) {
                moby_set_state(object, 4, -1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 8);
            }
            if ((g_frame_l03_counter & 15) == (((int)object >> 8) & 15))
                state->side = moby_count_teammates_by_side(object, (&g_hero.motion));
            break;
        case 5:
            if (flag_set_first_pending(object)) {
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, math_random_int_below(ANIM_FRAMES(0x50)), 17);
                state->move.arrive_distance = 0.1f;
            }
            point.f[0] = FastCos(state->dodge_yaw); point.f[1] = FastSin(state->dodge_yaw); point.f[2] = 0;
            FastVecAdd(&point, &point, object->position);
            bot_move_toward_waypoint_pal(object, (int)&point, 1);
            if (object->state_time >= 51) {
                state->move.arrive_distance = g_bot_move_speed;
                moby_set_state(object, 4, 1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 8);
            }
            break;
        case 6:
        case 8:
            if (flag_set_first_pending(object)) {
                if (object->state == 8) { if (object->next_seq != 7) anim_start_blended_pal(object, 7, 0, 17); }
                else if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 17);
            }
            moby_start_effect_from_entry((int)object, fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
            if (object->anim_flags & 2) moby_set_state(object, 4, -1);
            break;

        case 7:
            if (flag_set_first_pending(object)) state->move.arrive_distance = 0.1f;
            if (vec_distance_xy(object->position, state->goal) > state->move.arrive_distance) {
                bot_move_toward_waypoint_pal(object, (int)state->goal, 0);
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, math_random_int_below(ANIM_FRAMES(0x50)), 17);
            } else if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 17);
            if (fast_dec_word_timer(&state->wait_timer)) moby_set_state(object, 4, -1);
            break;
        case 12:
            bot_move_toward_waypoint_pal(object, (int)state->goal, 0);
            if ((g_frame_l03_counter & 3) == (((int)object >> 8) & 3))
                state->move.radius = group_is_nearest_to_target(object, state->goal) ? 0.11f : 0.15f;
            if (!moby_get_count_in_state_two(state->work_place)) {
                moby_set_state(object, 4, 1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 8);
            } else if (state->move.target_distance < state->move.arrive_distance) moby_set_state(object, 13, -1);
            break;
        case 13:
            if (flag_set_first_pending(object)) {
                moby_decrement_count_and_finish(state->work_place, (u32)object); state->move.walk_angle = 0.174532949924469f;
                vec_transform_by_object_or_given((char *)state->work_place, state->move.velocity, state->move.velocity, 0);
                state->move.velocity[1] = 0;
                matrix_mul_vec3(state->move.velocity, state->move.velocity, state->work_place->rot_rows); state->move.radius = 0;
            }
            bot_move_toward_waypoint_pal(object, (int)state->work_place->position, 0);
            if (vec_distance_xy(object->position, state->work_place->position) < 0.1f) { DeleteMoby(object); return; }
            break;
        case 9:
            if ((g_frame_l03_counter & 7) == (((int)object >> 8) & 7)) state->work_place = moby_find_nearest_tilt_target(object);
            parent = state->move.wall_moby;
            if (parent) {
                if (state->move.ground_moby && state->move.ground_moby->oclass == 0x97A /* moby class 2426 */) heading = object->rot[2];
                else {
                    heading = fast_arc_tan(*(float *)(parent + 0x10) - object->position[0], *(float *)(parent + 0x14) - object->position[1]);
                    turn = fast_subtract_rotations(heading, object->rot[2]);
                    heading = FastAddRotations(turn < 0.0f ? -1.5707963705062866f : 1.5707963705062866f, object->rot[2]);
                }
                entity_stun_in_front(object, heading);
            }
            target = state->work_place;
            if (!target) {
                moby_set_state(object, 11, -1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 17);
                break;
            }
            bot_move_toward_waypoint_pal(object, (int)(target + 0x10), 0);
            if ((g_frame_l03_counter & 3) == (((int)object >> 8) & 3)) {
                qcopy(&point, object->position); point.f[2] += 0.2f;
                vec_scale_to_length(&other, object->rot_rows, 0.3330000042915344f);
                FastVecAdd(&other, &other, object->position); other.f[2] += 0.2f;
                if (CollLine(&point, &other, 0, object, 0) && g_collision_hit_result[0] == state->work_place) {
                    moby_set_state(object, 10, -1);
                    if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8);
                }
            }
            break;
        case 10:
            if (math_is_value_within_step_pal((char *)object, 14.0f))
                coll_test_hit_at_bone(0.3330000042915344f, 4.0f, 1.0f, object, 1, 0x10000, 0, 1, 0);
            else if (object->anim_flags & 2) {
                state->work_place = moby_find_nearest_tilt_target(object);
                if (state->work_place) {
                    moby_set_state(object, 9, -1);
                    if (object->next_seq != 3) anim_start_blended_pal(object, 3, math_random_int_below(ANIM_FRAMES(0x54)), 8);
                } else {
                    moby_set_state(object, 11, -1);
                    if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 8);
                }
            }
            break;
        case 11:
            if ((g_frame_l03_counter & 7) == (((int)object >> 8) & 7)) state->work_place = moby_find_nearest_tilt_target(object);
            bot_update_head_tilt_pal(object);
            if (state->work_place) {
                moby_set_state(object, 9, -1);
                if (object->next_seq != 3) anim_start_blended_pal(object, 3, math_random_int_below(ANIM_FRAMES(0x54)), 17);
            } else if (object->state_time >= 251) {
                moby_set_state(object, 4, 1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(ANIM_FRAMES(0x48)), 17);
            }
            break;
        case 14:
            bot_move_toward_waypoint_pal(object, (int)state->goal, 0);
            if (flag_set_first_pending(object)) g_bot_flag_reset_first[0] = -1;
            if (state->move.wall_moby) entity_stun_in_front(object, FastAddRotations(object->rot[2], 3.141592741012573f));
            if (state->move.result & 0x80) moby_set_state(object, 15, -1);
            break;
        case 15:
            if (flag_set_first_pending(object)) {
                if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8);
                object->collision = 0;
                FastVecSub(state->goal, state->goal, state->work_place->position);
                vec_transform_by_object_or_given((char *)state->work_place, state->goal, state->goal, 0);
                state->goal[1] = 0;
                if (state->goal[0] < state->goal[1]) state->goal[0] = -3.8f;
                else state->goal[0] = 3.8f;
                matrix_mul_vec3(state->goal, state->goal, state->work_place->rot_rows);
                FastVecAdd(state->goal, state->goal, state->work_place->position);
            }
            heading = fast_arc_tan(state->work_place->position[0] - object->position[0], state->work_place->position[1] - object->position[1]);
            moby_start_effect_from_entry((int)object, heading);
            if (moby_get_anim_value((char *)object) > 11.0f) vec_step_toward_target_limited(object->position, state->goal, 0.16000001f);
            if (object->anim_flags & 2) {
                route_set_node_enabled_flag(state->route, state->work_place->position, 1);
                moby_set_state(object, 16, -1);
                if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 5);
                moby_set_flag_bit(state->work_place, 1);
            }
            break;
        case 16:
            if (flag_set_first_pending(object)) state->move.ground_moby = 0;
            if (vec_distance_xy((&g_hero.motion), state->work_place->position) > 12.0f &&
                !group_is_state_word_matching(object) && !moby_check_against_stored_value(state->work_place, (&g_hero.motion)))
                moby_place_held_object_pal(object);
            break;
        case 17:
            FastVecSub(&point, state->goal, object->position);
            vec_clamp_length(point.f, 0.50000006f);
            FastVecAdd(object->position, object->position, &point);
            if (object->seq == object->next_seq) {
                qcopy(object->position, state->goal);
                moby_set_state(object, 6, 1);
            }
            break;
        case 18:
            bot_move_toward_waypoint_pal(object, (int)state->goal, 0);
            if (state->move.wall_moby) entity_stun_in_front(object, FastAddRotations(object->rot[2], 3.141592741012573f));
            if (state->move.result & 0x80) {
                moby_set_state(object, 19, -1);
                moby_set_flag_bit(state->work_place, 1);
            }
            break;
        case 19:
            if (flag_set_first_pending(object) && object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8);
            moby_start_effect_from_entry((int)object, fast_arc_tan(state->work_place->position[0] - object->position[0], state->work_place->position[1] - object->position[1]));
            if (object->seq == object->next_seq) {
                if (moby_get_anim_value((char *)object) >= 10.0f) {
                    moby_transform_joint_to_world((char *)object, 3, (char *)&point);
                    moby_set_height_offset(state->work_place, point.f[2] - object->position[2]);
                }
                if (object->anim_flags & 2) {
                    moby_set_state(object, 6, 1); moby_set_flag_bit(state->work_place, 0);
                }
            }
            g_bot_state_id[0] = -1;
            break;
        case 20:
            bot_move_toward_waypoint_pal(object, (int)state->goal, 0);
            if (state->move.wall_moby) entity_stun_in_front(object, FastAddRotations(object->rot[2], 3.141592741012573f));
            if (state->move.result & 0x80) moby_set_state(object, 21, -1);
            break;
        case 21:
            if (flag_set_first_pending(object)) {
                if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 8);
                g_timed_effect_id[0] = -1;
            }
            moby_start_effect_from_entry((int)object, fast_arc_tan(state->work_place->position[0] - object->position[0], state->work_place->position[1] - object->position[1]));
            if (object->anim_flags & 2) moby_set_state(object, 6, 1);
            else if (math_is_value_within_step_pal((char *)object, 20.0f)) moby_set_flag_bit(state->work_place, 1);
            break;
        case 22: {
            MotionVector *offset;
            FastVecAdd(object->position, object->position, state->move.velocity);
            qzero_nc(&point); qzero_nc(&other);
            type = object->oclass;
            height = 0.8f;
            switch (type) {
            case MOBY_CLASS_GADGEBOT:
                height = 0.3f;
            case MOBY_CLASS_BRIDGEBOT:
            case 0x93C /* moby class 2364 */:
            default:
                do {
                    point.f[2] = height;
                } while (0);
                other.f[2] = height;
                break;
            }
            offset = &other;
            matrix_mul_vec3(&point, &point, object->rot_rows);
            if (state->move.velocity[2] < 0.0f) {
                state->move.velocity[2] -= state->fall_gravity;
                if (object->rot[1] > 0.0f) math_step_value_toward_target(&object->rot[1], &state->tilt_velocity, 0, 0.010053098f, 0.010053098f, 0.5026549f);
                else object->rot[1] = fast_subtract_rotations(object->rot[1], 0.5026549f);
                if (object->position[2] < state->ground_height) {
                    floor = coll_probe_ground_height_below(object->position, 0, 0.5f);
                    if (object->position[2] <= floor) {
                        object->position[2] = floor; moby_set_state(object, 4, 1);
                        for (member = g_moby_record_base; member <= g_moby_record_end; member += 256) {
                            if (*(s16 *)(member + 0xAA) == 0xF2D /* moby class 3885 */ && route_check_object_points(member, object->position, object->position)) {
                                state->route = ((int)member - (int)g_moby_record_base) >> 8;
                                state->route_start = -1; state->route_end = -1;
                            }
                        }
                    }
                }
            } else {
                state->move.velocity[2] -= state->unk_394; object->rot[1] = fast_subtract_rotations(object->rot[1], 0.5026549f);
            }
            euler_rotation_basis(object->rot_rows, object->rot);
            matrix_mul_vec3(offset, offset, object->rot_rows);
            FastVecSub(&delta, &point, offset);
            FastVecAdd(object->position, object->position, &delta);
            break;
        }
        }
    }
    code = object->state;
    if (code != 22 && code != 1 && code != 15 && code != 16 && (state->move.ground_height < object->position[2] - 0.05f || state->move.ground_moby)) {
        float zero = 0.0f;
        object->rot[0] = zero; object->rot[1] = zero; moby_step_at_own_position_pal((char *)object);
    }
    bot_update_timers_and_path_pal(object);
    func_002A677C(object);
}
