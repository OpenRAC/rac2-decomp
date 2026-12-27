#include "common.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/math.h"

extern int g_level_frame_count_l07 MACRO_ADDR;
extern LevelChunks g_level_chunks_l07 NOT_SDA;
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
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);

/* Update the entity's submode, movement target and timed attack actions. */
void UpdateSiberiusEntityActions(Moby *actor)
{
    SiberiusEntityActionsVars *state = actor->pvars;
    float time;
    int result;
    int choices[4];
    if (g_level_frame_count_l07 >= 2 && g_level_chunks_l07.current != state->needed_cutscene) return;
    if (shooter_entity_base_update(actor)) goto cleanup;
    {
        switch (actor->behavior) {
        case SIBERIUS_ENTITY_IS_CALM:
            if (state->is_leader == 1) {moby_set_state(actor, SIBERIUS_ENTITY_CHASES, SIBERIUS_ENTITY_FIGHTS); break;}
            if (state->was_hit) {
                moby_set_state(actor, SIBERIUS_ENTITY_STANDS_ALERT, SIBERIUS_ENTITY_IS_ALERT);
                state->was_hit = 0;
                if (state->call_delay < 300) state->call_delay = math_random_int_range(480, 600);
            }
            break;
        case SIBERIUS_ENTITY_IS_ALERT:
            if (state->is_leader == 1) moby_set_state(actor, SIBERIUS_ENTITY_CHASES, SIBERIUS_ENTITY_FIGHTS);
            break;
        case SIBERIUS_ENTITY_FIGHTS:
            follow_camera_set_distance(0, g_follow_cam_distance, 0.003f);
            follow_camera_set_height(g_follow_cam_height, 0.003f);
            if (flag_set_second_pending(actor))
                moby_set_controller_speed_limits(actor, g_entity_accel_limit*PER_SEC_SQ(1), g_entity_speed_limit*PER_SEC(1), g_entity_turn_accel_limit*DEG_PER_SEC_SQ(1), g_entity_turn_speed_limit*DEG_PER_SEC(1));
            if (state->is_leader != 1 && actor->state != SIBERIUS_ENTITY_HITS) {
                if ((s32)state->platform) moby_set_state(actor, SIBERIUS_ENTITY_STANDS_ALERT, SIBERIUS_ENTITY_IS_ALERT);
                else moby_set_state(actor, SIBERIUS_ENTITY_WANDERS_ALERT, SIBERIUS_ENTITY_IS_ALERT);
                state->call_delay = math_random_int_range(580, 600);
            }
            break;
        case SIBERIUS_ENTITY_WAS_HIT:
            result = moby_dispatch_action_by_kind(actor, &state->reaction.fade.timer);
            if (result & 1) {
                entity_spawn_death_effects(actor);
cleanup:
                /* The initialization helper also reaches this shared cleanup. */
                DeleteMoby(actor);
                return;
            }
            if (result & 2) {moby_set_state(actor, SIBERIUS_ENTITY_HITS, SIBERIUS_ENTITY_FIGHTS);state->call_delay = math_random_int_range(580, 600);}
            break;
        }
    }
    switch (actor->state) {
    case SIBERIUS_ENTITY_STANDS:
        if (flag_set_first_pending(actor) && actor->next_seq != 2) anim_start_blended(actor, 2, 0, 20);
        if ((actor->anim_flags & MOBY_ANIM_ENDED) && !(s32)state->platform) moby_set_state(actor, SIBERIUS_ENTITY_WANDERS, -1);
        break;
    case SIBERIUS_ENTITY_WANDERS: {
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
        result = moby_turn_toward_target_l01(actor, state->target);
        if (result == 128 || (state->move.blocked_frames && actor->state_time > 40) || actor->state_time > 180) moby_set_state(actor, SIBERIUS_ENTITY_STANDS, -1);
        break;
    }
    case SIBERIUS_ENTITY_STANDS_ALERT:
        if (flag_set_first_pending(actor)) {
            *(struct Choice61 *)choices = g_entity_choice_set;
            if (actor->next_seq != choices[math_random_int_below(4)]) anim_start_blended(actor, choices[math_random_int_below(4)], 0, 20);
        }
        if ((actor->anim_flags & MOBY_ANIM_ENDED) && !(s32)state->platform) moby_set_state(actor, SIBERIUS_ENTITY_WANDERS_ALERT, -1);
        break;
    case SIBERIUS_ENTITY_WANDERS_ALERT: {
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
        if (result == 128 || (state->move.blocked_frames && actor->state_time > 40) || actor->state_time > 180) moby_set_state(actor, SIBERIUS_ENTITY_STANDS_ALERT, -1);
        break;
    }
    case SIBERIUS_ENTITY_CHASES:
        if (flag_set_first_pending(actor) && actor->next_seq != 11) anim_start_blended(actor, 11, 0, 20);
        moby_turn_toward_target_and_step(actor, state->aim.position, 0);
        if (vec_distance_xy(actor->position, state->aim.position) < g_entity_arrive_distance) moby_set_state(actor, SIBERIUS_ENTITY_HITS, -1);
        break;
    case SIBERIUS_ENTITY_HITS:
        if (flag_set_first_pending(actor) && actor->next_seq != 12) anim_start_blended(actor, 12, 5, 10);
        time = moby_get_anim_value(actor);
        if (time < 19) moby_start_effect_from_entry(actor, fast_arc_tan(state->aim.position[0]-actor->position[0], state->aim.position[1]-actor->position[1]));
        else if (time<=22) {
            coll_sweep_from_object(actor, (state->first_blade)+0x10, 0.333f, 1, (float)state->info.damage, 1.0f, 0, 1, 0);
            coll_sweep_from_object(actor, (state->second_blade)+0x10, 0.333f, 1, (float)state->info.damage, 1.0f, 0, 1, 0);
        }
        if (actor->anim_flags & MOBY_ANIM_ENDED) {
            time = vec_distance_xy(actor->position, state->aim.position);
            if (g_entity_arrive_distance+0.5f < time ||
                FastDiffRots(actor->rot[2], fast_arc_tan(state->aim.position[0]-actor->position[0], state->aim.position[1]-actor->position[1])) > DEG(20))
                moby_set_state(actor, SIBERIUS_ENTITY_CHASES, -1);
        }
        break;
    case SIBERIUS_ENTITY_WAITS_FOR_GROUP:
        if (!moby_count_group_not_in_state(state->watched_group, -1) || state->info.health < state->info.max_health) moby_set_state(actor, SIBERIUS_ENTITY_GETS_UP, -1);
        break;
    case SIBERIUS_ENTITY_GETS_UP:
        if (flag_set_first_pending(actor) && actor->next_seq != 1) anim_start_blended(actor, 1, 0, 2);
        if (actor->anim_flags & MOBY_ANIM_ENDED) moby_set_state(actor, SIBERIUS_ENTITY_CHASES, -1);
        break;
    }
    entity_finish_update(actor);
}
