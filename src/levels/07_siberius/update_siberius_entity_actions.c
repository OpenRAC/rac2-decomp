#include "common.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"

extern int g_frame_l07_counter MACRO_ADDR;
extern int g_cutscene_l07_active_flag NOT_SDA;
extern float g_entity_arrive_distance __attribute__((sda));
extern float g_entity_accel_limit __attribute__((sda));
extern float g_entity_speed_limit __attribute__((sda));
extern float g_entity_turn_accel_limit __attribute__((sda));
extern float g_entity_turn_speed_limit __attribute__((sda));
extern float g_follow_cam_distance __attribute__((sda));
extern float g_follow_cam_height __attribute__((sda));
extern struct Choice61 {int a, b, c, d;} g_entity_choice_set;
extern int shooter_entity_base_update(void *);
extern void entity_spawn_death_effects(void *);
extern void entity_finish_update(void *);
extern void moby_set_state(void *, int, int);
extern int math_random_int_range(int, int);
extern void follow_camera_set_distance(int, float, float);
extern void follow_camera_set_height(float, float);
extern int flag_set_second_pending(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void DeleteMoby(void *);
extern int flag_set_first_pending(void *);
extern void anim_start_blended(void *, int, int, int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern int moby_l01_turn_toward_target(void *, void *);
extern int math_random_int_below(int);
extern int moby_check_target_point_from_offset(void *, void *);
extern float fast_arc_tan(float, float);
extern int moby_move_to_target_temp_limits(void *, void *, int, float, float, float);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern float moby_get_anim_value(void *);
extern int moby_start_effect_from_entry(void *, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, int, float, int, int);
extern float FastDiffRots(float, float);
extern int moby_count_group_not_in_state(int, int);

/* Update the entity's submode, movement target and timed attack actions. */
void UpdateSiberiusEntityActions(Moby *actor)
{
    SiberiusEntityActionsVars *state = actor->pvars;
    float time;
    int result;
    int choices[4];
    if (g_frame_l07_counter >= 2 && g_cutscene_l07_active_flag != state->needed_cutscene) return;
    if (shooter_entity_base_update(actor)) goto cleanup;
    {
        switch (actor->behavior) {
        case 0:
            if (state->is_leader == 1) {moby_set_state(actor, 6, 2); break;}
            if (state->was_hit) {
                moby_set_state(actor, 3, 1);
                state->was_hit = 0;
                if (state->call_delay < 300) state->call_delay = math_random_int_range(480, 600);
            }
            break;
        case 1:
            if (state->is_leader == 1) moby_set_state(actor, 6, 2);
            break;
        case 2:
            follow_camera_set_distance(0, g_follow_cam_distance, 0.003f);
            follow_camera_set_height(g_follow_cam_height, 0.003f);
            if (flag_set_second_pending(actor))
                moby_set_controller_speed_limits(actor, g_entity_accel_limit*0.00027777778f, g_entity_speed_limit*0.016666668f, g_entity_turn_accel_limit*4.848137450608192e-06f, g_entity_turn_speed_limit*0.0002908882452175021f);
            if (state->is_leader != 1 && actor->state != 7) {
                if ((s32)state->platform) moby_set_state(actor, 3, 1);
                else moby_set_state(actor, 4, 1);
                state->call_delay = math_random_int_range(580, 600);
            }
            break;
        case 3:
            result = moby_dispatch_action_by_kind(actor, &state->reaction.fade.timer);
            if (result & 1) {
                entity_spawn_death_effects(actor);
cleanup:
                /* The initialization helper also reaches this shared cleanup. */
                DeleteMoby(actor);
                return;
            }
            if (result & 2) {moby_set_state(actor, 7, 2);state->call_delay = math_random_int_range(580, 600);}
            break;
        }
    }
    switch (actor->state) {
    case 1:
        if (flag_set_first_pending(actor) && actor->next_seq != 2) anim_start_blended(actor, 2, 0, 20);
        if ((actor->anim_flags & MOBY_ANIM_ENDED) && !(s32)state->platform) moby_set_state(actor, 2, -1);
        break;
    case 2: {
        float radius, angle;
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != 8) anim_start_blended(actor, 8, 0, 20);
            radius = math_random_float_range(0, 5);
            angle = math_random_angle();
            state->target[0] = FastCos(angle)*radius;
            state->target[1] = FastSin(angle)*radius;
            state->target[2] = 0;
            FastVecAdd(state->target, state->target, state->target_offset);
        }
        result = moby_l01_turn_toward_target(actor, state->target);
        if (result == 128 || (state->move.blocked_frames && actor->state_time > 40) || actor->state_time > 180) moby_set_state(actor, 1, -1);
        break;
    }
    case 3:
        if (flag_set_first_pending(actor)) {
            *(struct Choice61 *)choices = g_entity_choice_set;
            if (actor->next_seq != choices[math_random_int_below(4)]) anim_start_blended(actor, choices[math_random_int_below(4)], 0, 20);
        }
        if ((actor->anim_flags & MOBY_ANIM_ENDED) && !(s32)state->platform) moby_set_state(actor, 4, -1);
        break;
    case 4: {
        float radius, angle;
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != 8) anim_start_blended(actor, 8, 0, 20);
            radius = math_random_float_range(0, 3);
            angle = math_random_angle();
            state->target[0] = FastCos(angle)*radius;
            state->target[1] = FastSin(angle)*radius;
            state->target[2] = 0;
            FastVecAdd(state->target, state->target, state->target_offset);
        }
        moby_check_target_point_from_offset(actor, state->aim.position);
        angle = fast_arc_tan(state->target[0]-actor->position[0], state->target[1]-actor->position[1]);
        result = moby_move_to_target_temp_limits(actor, state->target, 16, angle, -1, -1);
        if (result == 128 || (state->move.blocked_frames && actor->state_time > 40) || actor->state_time > 180) moby_set_state(actor, 3, -1);
        break;
    }
    case 6:
        if (flag_set_first_pending(actor) && actor->next_seq != 11) anim_start_blended(actor, 11, 0, 20);
        moby_turn_toward_target_and_step(actor, state->aim.position, 0);
        if (vec_distance_xy(actor->position, state->aim.position) < g_entity_arrive_distance) moby_set_state(actor, 7, -1);
        break;
    case 7:
        if (flag_set_first_pending(actor) && actor->next_seq != 12) anim_start_blended(actor, 12, 5, 10);
        time = moby_get_anim_value(actor);
        if (time < 19) moby_start_effect_from_entry(actor, fast_arc_tan(state->aim.position[0]-actor->position[0], state->aim.position[1]-actor->position[1]));
        else if (time<=22) {
            coll_sweep_from_object(actor, ((char *)state->first_blade)+0x10, 1, 0.333f, (float)state->info.damage, 0, 1.0f, 1, 0);
            coll_sweep_from_object(actor, ((char *)state->second_blade)+0x10, 1, 0.333f, (float)state->info.damage, 0, 1.0f, 1, 0);
        }
        if (actor->anim_flags & MOBY_ANIM_ENDED) {
            time = vec_distance_xy(actor->position, state->aim.position);
            if (g_entity_arrive_distance+0.5f < time ||
                FastDiffRots(actor->rot[2], fast_arc_tan(state->aim.position[0]-actor->position[0], state->aim.position[1]-actor->position[1])) > 0.349065899848938f)
                moby_set_state(actor, 6, -1);
        }
        break;
    case 9:
        if (!moby_count_group_not_in_state(state->watched_group, -1) || state->info.health < state->info.max_health) moby_set_state(actor, 10, -1);
        break;
    case 10:
        if (flag_set_first_pending(actor) && actor->next_seq != 1) anim_start_blended(actor, 1, 0, 2);
        if (actor->anim_flags & MOBY_ANIM_ENDED) moby_set_state(actor, 6, -1);
        break;
    }
    entity_finish_update(actor);
}
