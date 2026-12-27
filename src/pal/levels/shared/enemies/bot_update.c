#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/render.h"
/* bot_update_pal, the PAL copy of bot_update (bot_update.c): the same C, where the
   per-frame rates and angles take PAL's 50 Hz values (x 6/5, or x 36/25 for accelerations), the frame
   counts (most of them) and frame tests are scaled (PAL_FRAMES(x): 10 -> 8, 15 -> 12, 20 -> 17, 60 -> 50) and the
   callees are PAL's own. Own unit: -G8 globals, the hazard-nop branch label and -malign-loops=2. */
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/bot.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"

typedef struct {
    u8 reserved00[0x18]; u8 enabled, count, kind; u8 reserved1B[0x65]; u8 payload[1];
} DispatchContext;

extern u16 g_bot_voice_played_first[], g_bot_voice_played_second[], g_bot_voice_played_third[];
extern u16 g_bot_flag_reset_first[], g_bot_state_id[], g_timed_effect_id[];
extern int g_bot_voice_counter[];
extern int g_level_frame_count_l03 MACRO_ADDR;
extern Moby *g_moby_pool_start_l03 MACRO_ADDR;
extern u8 *g_moby_pool_end_l03 MACRO_ADDR;
extern CollisionHit g_collision_hit_l03;
extern float g_bot_move_speed __attribute__((sda));
extern float g_bot_chase_distance __attribute__((sda));
extern float g_bot_speed_limit_a __attribute__((sda));
extern float g_bot_turn_limit_a __attribute__((sda));
extern float g_bot_speed_limit_b __attribute__((sda));
extern float g_bot_turn_limit_b __attribute__((sda));
extern void update_commanded_moby_pal(u8 *);
extern int subtitle_request_voice_line_pal(int, int);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern void moby_push_toward_target_pal(u8 *, void *);
extern void moby_turn_toward_move_direction_pal(u8 *);
extern void bot_update_head_tilt_pal(u8 *);
extern int bot_move_toward_waypoint_pal(u8 *, void *, int);
extern int moby_anim_passes_pal(char *, float);
extern int coll_test_hit_at_bone(float, float, float, void *, int, int, int, int, int);
extern void moby_place_held_object_pal(void *);
extern void bot_update_timers_and_path_pal(u8 *);
extern int moby_step_at_own_position_pal(char *);

/* Per-frame update for the robot enemies: sets speeds by kind, then runs its state machine (walk, turn, hunt, jump, fall). (PAL: 50 Hz speeds and frame counts) */
void bot_update_pal(Moby *object)
{
    Vec4 point, other, delta;
    BotVars *state = object->pvars;
    Moby *target;
    Moby *parent;
    u8 *member, *pos, *mtx, *rot;
    u32 dispatch;
    int type, code, i, entered;
    float heading, turn, distance, floor, height;
    update_commanded_moby_pal(object);
    switch (object->behavior) {
    case BOT_STAYS:
        break;
    case BOT_FOLLOWS_HERO:
        if (moby_enters_behavior(object)) {
            moby_set_controller_speed_limits(object, g_bot_speed_limit_b * PAL_ACCEL(PER_SEC_SQ(1)), g_bot_turn_limit_b * PAL_SPEED(PER_SEC(1)),
                          PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(360))));
            state->move.braking = PAL_ACCEL(PER_SEC_SQ(6));
            state->move.arrive_distance = g_bot_move_speed;
        }
        break;
    case BOT_ATTACKS:
        if (moby_enters_behavior(object)) {
            moby_set_controller_speed_limits(object, g_bot_speed_limit_a * PAL_ACCEL(PER_SEC_SQ(1)), g_bot_turn_limit_a * PAL_SPEED(PER_SEC(1)),
                          PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            state->move.arrive_distance = 0.0f; state->move.braking = PAL_ACCEL(PER_SEC_SQ(20));
        }
        break;
    case BOT_WORKS:
        if (moby_enters_behavior(object)) {
            moby_set_controller_speed_limits(object, g_bot_speed_limit_b * PAL_ACCEL(PER_SEC_SQ(1)), g_bot_turn_limit_b * PAL_SPEED(PER_SEC(1)),
                          PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            state->move.braking = PAL_ACCEL(PER_SEC_SQ(20)); state->move.arrive_distance = 0.1f;
        }
        break;
    case BOT_MAKES_BRIDGE:
        moby_set_controller_speed_limits(object, g_bot_speed_limit_b * PAL_ACCEL(PER_SEC_SQ(1)), g_bot_turn_limit_b * PAL_SPEED(PER_SEC(1)),
                      PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(360))));
        state->move.braking = PAL_ACCEL(PER_SEC_SQ(6)); state->move.arrive_distance = 0.4f;
        break;
    case BOT_USES_HAMMER:
        moby_set_controller_speed_limits(object, g_bot_speed_limit_b * PAL_ACCEL(PER_SEC_SQ(1)), g_bot_turn_limit_b * PAL_SPEED(PER_SEC(1)),
                      PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(360))));
        state->move.braking = PAL_ACCEL(PER_SEC_SQ(6)); state->move.arrive_distance = 0.05f;
        break;
    case BOT_USES_LIFT:
        moby_set_controller_speed_limits(object, g_bot_speed_limit_b * PAL_ACCEL(PER_SEC_SQ(1)), g_bot_turn_limit_b * PAL_SPEED(PER_SEC(1)),
                      PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
        state->move.braking = PAL_ACCEL(0.005f); state->move.arrive_distance = 0.05f;
        break;
    case BOT_DIES:
        dispatch = moby_dispatch_action_by_kind(object, (DispatchContext *)&state->reaction);
        if (dispatch & 1) { DeleteMoby(object); return; }
        if (dispatch & 2) moby_set_state(object, BOT_STANDS, BOT_STAYS);
        break;
    }
    {
        switch (object->state) {
        case BOT_WAITS_TO_BE_FOUND:
            if (moby_is_switched_on(state->leader)) {
                type = object->oclass;
                switch (type) {
                case MOBY_CLASS_BRIDGEBOT:
                    if (g_bot_voice_played_first[0] == 0) subtitle_request_voice_line_pal(0x9CF, 0x26);
                    break;
                case MOBY_CLASS_BOT:
                    if (g_bot_voice_played_second[0] == 0) subtitle_request_voice_line_pal(0x9D1, 0x28);
                    break;
                case MOBY_CLASS_BOT_2:
                    if (g_bot_voice_played_third[0] == 0) subtitle_request_voice_line_pal(0xA08, 0x5F);
                    break;
                case MOBY_CLASS_GADGEBOT:
                default:
                    if (g_bot_voice_counter[0] >= 0) subtitle_request_voice_line_pal(0x9D2, 0x29);
                    break;
                }
                moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
            }
            break;
        case BOT_STANDS:
            if (g_hero.moby_ahead == object || g_hero.coll_hit_moby == object)
                moby_push_toward_target_pal(object, g_hero.motion.pos);
            moby_turn_toward_move_direction_pal(object);
            if (object->in_view) bot_update_head_tilt_pal(object);
            break;
        case BOT_WAITS:
            if (moby_enters_state(object)) {
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(15));
                state->dodge_chance = 2; qzero(state->move.velocity);
            }
            if (g_hero.moby_ahead == object || g_hero.coll_hit_moby == object)
                moby_push_toward_target_pal(object, g_hero.motion.pos);
            moby_turn_toward_move_direction_pal(object);
            distance = vec_distance_xy(object->position, g_hero.motion.pos);
            if (g_bot_chase_distance < distance && route_check_points((u32)state->route, object->position, g_hero.motion.pos)) {
                moby_set_state(object, BOT_FOLLOWS, -1);
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x50) + 0x10)), PAL_FRAMES(10));
            } else {
                if (object->in_view && object->seq != 1) {
                    if (state->dodge_chance < 5) moby_aim_body_toward_point(object, g_hero.motion.body_center);
                    else bot_update_head_tilt_pal(object);
                }
            }
            if ((object->anim_flags & MOBY_ANIM_ENDED) && object->seq == object->next_seq) {
                if (object->seq == 1)
                    anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(15));
                else if (!math_random_int_below(state->dodge_chance)) {
                    math_step_int_toward_target((int *)&state->dodge_chance, 10, 1);
                    if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, PAL_FRAMES(15));
                }
            }
            break;
        case BOT_FOLLOWS:
            if (!bot_move_toward_waypoint_pal(object, g_hero.motion.pos, 1) || state->move.target_distance < g_bot_move_speed ||
                (state->move.blocked_frames > PAL_FRAMES(60) && state->move.target_distance < g_bot_chase_distance)) {
                moby_set_state(object, BOT_WAITS, -1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(10));
            }
            if ((g_level_frame_count_l03 & 15) == (((int)object >> 8) & 15))
                state->side = moby_count_teammates_by_side(object, g_hero.motion.pos);
            break;
        case BOT_WALKS_BACK:
            if (moby_enters_state(object)) {
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x50) + 0x10)), PAL_FRAMES(20));
                state->move.arrive_distance = 0.1f;
            }
            point.f[0] = FastCos(state->dodge_yaw); point.f[1] = FastSin(state->dodge_yaw); point.f[2] = 0;
            FastVecAdd(&point, &point, object->position);
            bot_move_toward_waypoint_pal(object, &point, 1);
            if (object->state_time >= PAL_FRAMES(61)) {
                state->move.arrive_distance = g_bot_move_speed;
                moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(10));
            }
            break;
        case BOT_FACES_HERO:
        case BOT_IS_HIT:
            if (moby_enters_state(object)) {
                if (object->state == BOT_IS_HIT) { if (object->next_seq != 7) anim_start_blended_pal(object, 7, 0, PAL_FRAMES(20)); }
                else if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, PAL_FRAMES(20));
            }
            moby_start_effect_from_entry(object, fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
            if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, BOT_WAITS, -1);
            break;

        case BOT_WALKS_TO_GOAL:
            if (moby_enters_state(object)) state->move.arrive_distance = 0.1f;
            if (vec_distance_xy(object->position, state->goal) > state->move.arrive_distance) {
                bot_move_toward_waypoint_pal(object, state->goal, 0);
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x50) + 0x10)), PAL_FRAMES(20));
            } else if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(20));
            if (fast_dec_word_timer(&state->wait_timer)) moby_set_state(object, BOT_WAITS, -1);
            break;
        case BOT_WALKS_TO_WORK:
            bot_move_toward_waypoint_pal(object, state->goal, 0);
            if ((g_level_frame_count_l03 & 3) == (((int)object >> 8) & 3))
                state->move.radius = group_is_nearest_to_target(object, state->goal) ? 0.11f : 0.15f;
            if (!moby_get_count_in_state_two(state->work_place)) {
                moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(10));
            } else if (state->move.target_distance < state->move.arrive_distance) moby_set_state(object, BOT_STARTS_WORK, -1);
            break;
        case BOT_STARTS_WORK:
            if (moby_enters_state(object)) {
                moby_decrement_count_and_finish(state->work_place, object); state->move.walk_angle = DEG(10);
                vec_transform_by_object_or_given(state->work_place, state->move.velocity, state->move.velocity, 0);
                state->move.velocity[1] = 0;
                matrix_mul_vec3(state->move.velocity, state->move.velocity, state->work_place->rot_rows); state->move.radius = 0;
            }
            bot_move_toward_waypoint_pal(object, state->work_place->position, 0);
            if (vec_distance_xy(object->position, state->work_place->position) < 0.1f) { DeleteMoby(object); return; }
            break;
        case BOT_CHASES_ENEMY:
            if ((g_level_frame_count_l03 & 7) == (((int)object >> 8) & 7)) state->work_place = moby_find_nearest_tilt_target(object);
            parent = state->move.wall_moby;
            if (parent) {
                if (state->move.ground_moby && state->move.ground_moby->oclass == MOBY_CLASS_TOGGLING) heading = object->rot[2];
                else {
                    heading = fast_arc_tan(parent->position[0] - object->position[0], parent->position[1] - object->position[1]);
                    turn = fast_subtract_rotations(heading, object->rot[2]);
                    heading = FastAddRotations(turn < 0.0f ? -(PI / 2) : (PI / 2), object->rot[2]);
                }
                entity_stun_in_front(object, heading);
            }
            target = state->work_place;
            if (!target) {
                moby_set_state(object, BOT_LOOKS_FOR_ENEMY, -1);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(20));
                break;
            }
            bot_move_toward_waypoint_pal(object, target->position, 0);
            if ((g_level_frame_count_l03 & 3) == (((int)object >> 8) & 3)) {
                qcopy(&point, object->position); point.f[2] += 0.2f;
                vec_scale_to_length(&other, object->rot_rows, 0.333f);
                FastVecAdd(&other, &other, object->position); other.f[2] += 0.2f;
                if (CollLine(&point, &other, 0, object, 0) && (u8 *)g_collision_hit_l03.moby == state->work_place) {
                    moby_set_state(object, BOT_HITS_ENEMY, -1);
                    if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, PAL_FRAMES(10));
                }
            }
            break;
        case BOT_HITS_ENEMY:
            if (moby_anim_passes_pal(object, 14.0f))
                coll_test_hit_at_bone(0.333f, 4.0f, 1.0f, object, 1, 0x10000, 0, 1, 0);
            else if (object->anim_flags & MOBY_ANIM_ENDED) {
                state->work_place = moby_find_nearest_tilt_target(object);
                if (state->work_place) {
                    moby_set_state(object, BOT_CHASES_ENEMY, -1);
                    if (object->next_seq != 3) anim_start_blended_pal(object, 3, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x54) + 0x10)), PAL_FRAMES(10));
                } else {
                    moby_set_state(object, BOT_LOOKS_FOR_ENEMY, -1);
                    if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(10));
                }
            }
            break;
        case BOT_LOOKS_FOR_ENEMY:
            if ((g_level_frame_count_l03 & 7) == (((int)object >> 8) & 7)) state->work_place = moby_find_nearest_tilt_target(object);
            bot_update_head_tilt_pal(object);
            if (state->work_place) {
                moby_set_state(object, BOT_CHASES_ENEMY, -1);
                if (object->next_seq != 3) anim_start_blended_pal(object, 3, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x54) + 0x10)), PAL_FRAMES(20));
            } else if (object->state_time >= PAL_FRAMES(301)) {
                moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
                if (object->next_seq) anim_start_blended_pal(object, 0, math_random_int_below(*(u8 *)(*(u8 **)(((u8 *)object->pclass) + 0x48) + 0x10)), PAL_FRAMES(20));
            }
            break;
        case BOT_WALKS_TO_BRIDGE_PLACE:
            bot_move_toward_waypoint_pal(object, state->goal, 0);
            if (moby_enters_state(object)) g_bot_flag_reset_first[0] = -1;
            if (state->move.wall_moby) entity_stun_in_front(object, FastAddRotations(object->rot[2], PI));
            if (state->move.result & 0x80) moby_set_state(object, BOT_BECOMES_BRIDGE, -1);
            break;
        case BOT_BECOMES_BRIDGE:
            if (moby_enters_state(object)) {
                if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, PAL_FRAMES(10));
                object->collision = 0;
                FastVecSub(state->goal, state->goal, state->work_place->position);
                vec_transform_by_object_or_given(state->work_place, state->goal, state->goal, 0);
                state->goal[1] = 0;
                if (state->goal[0] < state->goal[1]) state->goal[0] = -3.8f;
                else state->goal[0] = 3.8f;
                matrix_mul_vec3(state->goal, state->goal, state->work_place->rot_rows);
                FastVecAdd(state->goal, state->goal, state->work_place->position);
            }
            heading = fast_arc_tan(state->work_place->position[0] - object->position[0], state->work_place->position[1] - object->position[1]);
            moby_start_effect_from_entry(object, heading);
            if (moby_get_anim_value(object) > 11.0f) vec_step_toward_target_limited(object->position, state->goal, PAL_SPEED(PER_SEC(8)));
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                route_set_node_enabled_flag(state->route, state->work_place->position, 1);
                moby_set_state(object, BOT_IS_BRIDGE, -1);
                if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 5);
                moby_switch(state->work_place, 1);
            }
            break;
        case BOT_IS_BRIDGE:
            if (moby_enters_state(object)) state->move.ground_moby = 0;
            if (vec_distance_xy(g_hero.motion.pos, state->work_place->position) > 12.0f &&
                !group_is_state_word_matching(object) && !moby_check_against_stored_value(state->work_place, g_hero.motion.pos))
                moby_place_held_object_pal(object);
            break;
        case BOT_STOPS_BEING_BRIDGE:
            FastVecSub(&point, state->goal, object->position);
            vec_clamp_length(point.f, PAL_SPEED(PER_SEC(25)));
            FastVecAdd(object->position, object->position, &point);
            if (object->seq == object->next_seq) {
                qcopy(object->position, state->goal);
                moby_set_state(object, BOT_FACES_HERO, BOT_FOLLOWS_HERO);
            }
            break;
        case BOT_WALKS_TO_HAMMER_PLACE:
            bot_move_toward_waypoint_pal(object, state->goal, 0);
            if (state->move.wall_moby) entity_stun_in_front(object, FastAddRotations(object->rot[2], PI));
            if (state->move.result & 0x80) {
                moby_set_state(object, BOT_HAMMERS, -1);
                moby_switch(state->work_place, 1);
            }
            break;
        case BOT_HAMMERS:
            if (moby_enters_state(object) && object->next_seq != 4) anim_start_blended_pal(object, 4, 0, PAL_FRAMES(10));
            moby_start_effect_from_entry(object, fast_arc_tan(state->work_place->position[0] - object->position[0], state->work_place->position[1] - object->position[1]));
            if (object->seq == object->next_seq) {
                if (moby_get_anim_value(object) >= 10.0f) {
                    moby_transform_joint_to_world(object, 3, (char *)&point);
                    moby_set_height_offset(state->work_place, point.f[2] - object->position[2]);
                }
                if (object->anim_flags & MOBY_ANIM_ENDED) {
                    moby_set_state(object, BOT_FACES_HERO, BOT_FOLLOWS_HERO); moby_switch(state->work_place, 0);
                }
            }
            g_bot_state_id[0] = -1;
            break;
        case BOT_WALKS_TO_LIFT_PLACE:
            bot_move_toward_waypoint_pal(object, state->goal, 0);
            if (state->move.wall_moby) entity_stun_in_front(object, FastAddRotations(object->rot[2], PI));
            if (state->move.result & 0x80) moby_set_state(object, BOT_LIFTS, -1);
            break;
        case BOT_LIFTS:
            if (moby_enters_state(object)) {
                if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, PAL_FRAMES(10));
                g_timed_effect_id[0] = -1;
            }
            moby_start_effect_from_entry(object, fast_arc_tan(state->work_place->position[0] - object->position[0], state->work_place->position[1] - object->position[1]));
            if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, BOT_FACES_HERO, BOT_FOLLOWS_HERO);
            else if (moby_anim_passes_pal(object, 20.0f)) moby_switch(state->work_place, 1);
            break;
        case BOT_FALLS: {
            Vec4 *offset;
            FastVecAdd(object->position, object->position, state->move.velocity);
            qzero_nc(&point); qzero_nc(&other);
            type = object->oclass;
            height = 0.8f;
            switch (type) {
            case MOBY_CLASS_GADGEBOT:
                height = 0.3f;
            case MOBY_CLASS_BRIDGEBOT:
            case MOBY_CLASS_BOT:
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
                if (object->rot[1] > 0.0f) math_step_value_toward_target(&object->rot[1], &state->tilt_velocity, 0, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(1440))));
                else object->rot[1] = fast_subtract_rotations(object->rot[1], PAL_SPEED(PER_SEC(DEG(1440))));
                if (object->position[2] < state->ground_height) {
                    floor = coll_probe_ground_height_below(object->position, 0, 0.5f);
                    if (object->position[2] <= floor) {
                        object->position[2] = floor; moby_set_state(object, BOT_WAITS, BOT_FOLLOWS_HERO);
                        for (member = g_moby_pool_start_l03; member <= g_moby_pool_end_l03; member += 256) {
                            if (((Moby *)member)->oclass == MOBY_CLASS_ROUTE_INIT_POOL_RECORD && route_check_object_points(member, object->position, object->position)) {
                                state->route = ((int)member - (int)g_moby_pool_start_l03) >> 8;
                                state->route_start = -1; state->route_end = -1;
                            }
                        }
                    }
                }
            } else {
                state->move.velocity[2] -= state->unk_394; object->rot[1] = fast_subtract_rotations(object->rot[1], PAL_SPEED(PER_SEC(DEG(1440))));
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
    if (code != BOT_FALLS && code != BOT_WAITS_TO_BE_FOUND && code != BOT_BECOMES_BRIDGE && code != BOT_IS_BRIDGE && (state->move.ground_height < object->position[2] - 0.05f || state->move.ground_moby)) {
        float zero = 0.0f;
        object->rot[0] = zero; object->rot[1] = zero; moby_step_at_own_position_pal(object);
    }
    bot_update_timers_and_path_pal(object);
    light_moby_from_zones(object);
}
