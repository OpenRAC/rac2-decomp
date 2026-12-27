#include "names.h"
#include "pvars/siberius_entity_actions.h"
/* siberius_entity_actions_update_pal, the PAL copy of UpdateSiberiusEntityActions: the same C, where the three
 * retimed 0x344 stores (480..600 and 580..600, twice) take PAL's 50 Hz scale. */
#include "common.h"
#include "structs/level_chunks.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/gameplay.h"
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
extern int shooter_entity_base_update_pal(void *);
extern void entity_spawn_death_effects_pal(void *);
extern void entity_finish_update_pal(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern int moby_move_to_target_temp_limits_pal(void *, void *, int, float, float, float);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, int, float, int, int);

/* Update the entity's submode, movement target and timed attack actions. */
void siberius_entity_actions_update_pal(Moby *moby)
{
    SiberiusEntityActionsVars *vars = moby->pvars;
    float anim_time;
    int result;
    int choices[4];
    if (g_level_frame_count_l07 >= 2 && g_level_chunks_l07.current != vars->needed_cutscene) return;
    if (shooter_entity_base_update_pal(moby)) goto cleanup;
    {
        switch (moby->behavior) {
        case SIBERIUS_ENTITY_IS_CALM:
            if (vars->is_leader == 1) {moby_set_state(moby, SIBERIUS_ENTITY_CHASES, SIBERIUS_ENTITY_FIGHTS); break;}
            if (vars->was_hit) {
                moby_set_state(moby, SIBERIUS_ENTITY_STANDS_ALERT, SIBERIUS_ENTITY_IS_ALERT);
                vars->was_hit = 0;
                if (vars->call_delay < 250) vars->call_delay = PAL_FRAMES(math_random_int_range(480, 600));
            }
            break;
        case SIBERIUS_ENTITY_IS_ALERT:
            if (vars->is_leader == 1) moby_set_state(moby, SIBERIUS_ENTITY_CHASES, SIBERIUS_ENTITY_FIGHTS);
            break;
        case SIBERIUS_ENTITY_FIGHTS:
            follow_camera_set_distance(0, g_follow_cam_distance, 0.003f);
            follow_camera_set_height(g_follow_cam_height, 0.003f);
            if (flag_set_second_pending(moby))
                moby_set_controller_speed_limits(moby, g_entity_accel_limit*0.00040000002f, g_entity_speed_limit*0.020000001f, g_entity_turn_accel_limit*6.981318e-6f, g_entity_turn_speed_limit*0.0003490659f);
            if (vars->is_leader != 1 && moby->state != SIBERIUS_ENTITY_HITS) {
                if (vars->platform) moby_set_state(moby, SIBERIUS_ENTITY_STANDS_ALERT, SIBERIUS_ENTITY_IS_ALERT);
                else moby_set_state(moby, SIBERIUS_ENTITY_WANDERS_ALERT, SIBERIUS_ENTITY_IS_ALERT);
                vars->call_delay = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
            }
            break;
        case SIBERIUS_ENTITY_WAS_HIT:
            result = moby_dispatch_action_by_kind(moby, &vars->reaction);
            if (result & 1) {
                entity_spawn_death_effects_pal(moby);
cleanup:
                /* The initialization helper also reaches this shared cleanup. */
                DeleteMoby(moby);
                return;
            }
            if (result & 2) {moby_set_state(moby, SIBERIUS_ENTITY_HITS, SIBERIUS_ENTITY_FIGHTS);vars->call_delay = PAL_FRAMES(math_random_int_range(580, 600));}
            break;
        }
    }
    switch (moby->state) {
    case SIBERIUS_ENTITY_STANDS:
        if (flag_set_first_pending(moby) && moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 17);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && !vars->platform) moby_set_state(moby, SIBERIUS_ENTITY_WANDERS, -1);
        break;
    case SIBERIUS_ENTITY_WANDERS: {
        float radius, angle;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 8) anim_start_blended_pal(moby, 8, 0, 17);
            radius = math_random_float_range(0, 5);
            angle = math_random_angle();
            vars->target[0] = FastCos(angle)*radius;
            vars->target[1] = FastSin(angle)*radius;
            vars->target[2] = 0;
            FastVecAdd(vars->target, vars->target, vars->target_offset);
        }
        result = moby_turn_toward_target_l01_pal(moby, vars->target);
        if (result == 128 || (vars->move.blocked_frames && moby->state_time > 33) || moby->state_time > 150) moby_set_state(moby, SIBERIUS_ENTITY_STANDS, -1);
        break;
    }
    case SIBERIUS_ENTITY_STANDS_ALERT:
        if (flag_set_first_pending(moby)) {
            *(struct Choice61 *)choices = g_entity_choice_set;
            if (moby->next_seq != choices[math_random_int_below(4)]) anim_start_blended_pal(moby, choices[math_random_int_below(4)], 0, 17);
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && !vars->platform) moby_set_state(moby, SIBERIUS_ENTITY_WANDERS_ALERT, -1);
        break;
    case SIBERIUS_ENTITY_WANDERS_ALERT: {
        float radius, angle;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 8) anim_start_blended_pal(moby, 8, 0, 17);
            radius = math_random_float_range(0, 3);
            angle = math_random_angle();
            vars->target[0] = FastCos(angle)*radius;
            vars->target[1] = FastSin(angle)*radius;
            vars->target[2] = 0;
            FastVecAdd(vars->target, vars->target, vars->target_offset);
        }
        moby_check_target_point_from_offset(moby, (u8 *)vars + 0x210);
        angle = fast_arc_tan(vars->target[0]-moby->position[0], vars->target[1]-moby->position[1]);
        result = moby_move_to_target_temp_limits_pal(moby, vars->target, 16, angle, -1, -1);
        if (result == 128 || (vars->move.blocked_frames && moby->state_time > 33) || moby->state_time > 150) moby_set_state(moby, SIBERIUS_ENTITY_STANDS_ALERT, -1);
        break;
    }
    case SIBERIUS_ENTITY_CHASES:
        if (flag_set_first_pending(moby) && moby->next_seq != 11) anim_start_blended_pal(moby, 11, 0, 17);
        moby_turn_toward_target_and_step_pal(moby, (u8 *)vars + 0x210, 0);
        if (vec_distance_xy(moby->position, (u8 *)vars + 0x210) < g_entity_arrive_distance) moby_set_state(moby, SIBERIUS_ENTITY_HITS, -1);
        break;
    case SIBERIUS_ENTITY_HITS:
        if (flag_set_first_pending(moby) && moby->next_seq != 12) anim_start_blended_pal(moby, 12, 5, 8);
        anim_time = moby_get_anim_value(moby);
        if (anim_time < 19) moby_start_effect_from_entry(moby, fast_arc_tan(*(float *)((u8 *)vars + 0x210)-moby->position[0], *(float *)((u8 *)vars + 0x214)-moby->position[1]));
        else if (anim_time<=22) {
            coll_sweep_from_object(moby, vars->first_blade+0x10, 1, 0.333f, (float)vars->info.damage, 0, 1.0f, 1, 0);
            coll_sweep_from_object(moby, vars->second_blade+0x10, 1, 0.333f, (float)vars->info.damage, 0, 1.0f, 1, 0);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            anim_time = vec_distance_xy(moby->position, (u8 *)vars + 0x210);
            if (g_entity_arrive_distance+0.5f < anim_time ||
                FastDiffRots(moby->rot[2], fast_arc_tan(*(float *)((u8 *)vars + 0x210)-moby->position[0], *(float *)((u8 *)vars + 0x214)-moby->position[1])) > 0.3490659f)
                moby_set_state(moby, SIBERIUS_ENTITY_CHASES, -1);
        }
        break;
    case SIBERIUS_ENTITY_WAITS_FOR_GROUP:
        if (!moby_count_group_not_in_state(vars->watched_group, -1) || vars->info.health < vars->info.max_health) moby_set_state(moby, SIBERIUS_ENTITY_GETS_UP, -1);
        break;
    case SIBERIUS_ENTITY_GETS_UP:
        if (flag_set_first_pending(moby) && moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 2);
        if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, SIBERIUS_ENTITY_CHASES, -1);
        break;
    }
    entity_finish_update_pal(moby);
}
