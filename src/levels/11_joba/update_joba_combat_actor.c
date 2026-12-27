#include "common.h"
#include "pvars/joba_fighter.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/particles.h"

/* Separate unit for GP-relative tuning and the state-machine jump table.
 * Unsplit GCSE edges share the goal pointer; disabling CSE jump following retains
 * the nullable target checks on frames when the group search is skipped.
 */


extern s32 g_level_frame_count_l11[] __attribute__((sda));
extern Moby *g_moby_pool_start_l11[] __attribute__((sda));
extern s32 g_moby_group_count_l11[] __attribute__((sda));
extern u16 *g_moby_group_lists_l11[];
extern float g_fighter_action_distance SDATA(D_L11_001B1D60);
extern s32 g_fighter_state_timeout SDATA(D_L11_001B1D64);
extern float g_fighter_damage_radius SDATA(D_L11_001B1D6C);
extern float g_fighter_damage_param_a SDATA(D_L11_001B1D70);
extern float g_fighter_damage_param_b SDATA(D_L11_001B1D74);
extern float g_fighter_hit_param_a SDATA(D_L11_001B1D78);
extern float g_fighter_hit_param_b SDATA(D_L11_001B1D7C);
extern float g_fighter_hit_param_c SDATA(D_L11_001B1D80);
extern float g_fighter_hit_param_d SDATA(D_L11_001B1D84);
extern float g_fighter_hit_param_e SDATA(D_L11_001B1D88);
extern float g_fighter_hit_param_f SDATA(D_L11_001B1D8C);
extern char *arena_get_center_point(void *);
extern int arena_is_point_in_polygon(void *, void *);
extern int arena_get_group_index(void *);
extern void fighter_pick_goal_near_target(void *, void *);
extern void fighter_choose_action(void *);
extern void fighter_reset_to_idle(char *);
extern void fighter_update_contacts(void *);
extern void fighter_count_frame_check_contact(void *);
extern int joba_turn_toward_group_entity(void *);
extern void joba_fighter_walk_dust(void *, void *);
extern float MobySpringTurn(void *, float, float *, float, float, float);
extern void joba_damage_objects_in_radius(void *, f32 *, float, float, float, float, float, float, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);

/* Per-frame update of the Joba fighter (moby class 3577): it walks toward its goal or the player, charges, and swings at close range. */
void UpdateJobaCombatActor(Moby *actor)
{
    JobaFighterVars *data = actor->pvars;
    float target[4];
    float scratch[4];
    float hit[4];
    float distance, heading, delta, animationFrame;
    int flags, secondaryState;
    u16 *ids;
    Moby *entity;

    if (actor->state == JOBA_FIGHTER_IS_OFF) return;
    fighter_update_contacts(actor);
    if (actor->state == JOBA_FIGHTER_IS_OFF) return;
    if (data->has_attack_turn == 0) {
        data->target = 0;
        if (actor->behavior == JOBA_FIGHTER_FIGHTS) moby_set_state(actor, JOBA_FIGHTER_WALKS_ABOUT, JOBA_FIGHTER_WAITS);
    }
    animationFrame = moby_get_anim_value(actor);
    if (data->target) {
        vec_copy(target, data->target->position);
        heading = fast_arc_tan(data->target->position[0] - actor->position[0],
                                data->target->position[1] - actor->position[1]);
    } else {
        vec_copy(target, &g_hero.motion);
        heading = fast_arc_tan(g_hero.motion.pos[0] - actor->position[0],
                                g_hero.motion.pos[1] - actor->position[1]);
    }
    delta = FastDiffRots(actor->rot[2], heading);
    distance = vec_distance_xy(actor->position, target);
    /* The entry substate also selects the initial walking animation. */
    secondaryState = actor->behavior;
    switch (secondaryState) {
    case 2:
        if (moby_enters_behavior(actor)) {
            actor->anim_speed = math_random_float_range(0.5f, 1.25f);
            moby_set_controller_speed_limits(actor, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (actor->next_seq != secondaryState) anim_start_blended(actor, 2, 0, 10);
            actor->command = 0;
            fighter_pick_goal_near_target(actor, arena_get_center_point(actor->parent));
            actor->state_time = 10000;
        }
        if (actor->command == 1 && actor->state_time >= 301) {
            if (actor->next_seq) anim_start_blended(actor, 0, 0, 10);
            actor->state_time = math_random_int_below(100);
        }
        if (data->has_attack_turn) {
            actor->anim_speed = 1.0f;
            moby_set_state(actor, JOBA_FIGHTER_GESTURES, JOBA_FIGHTER_FIGHTS);
        }
        if (actor->command == 0 && vec_distance_xy(actor->position, data->goal) < 0.5f)
            actor->command = 1;
        else moby_turn_toward_target_l01(actor, data->goal);
        break;
    case 3:
        break;
    case 4:
        flags = moby_update_hit_reaction(actor, &data->reaction.fade);
        if (flags & 1) {
            moby_set_anim_type_three(actor, 0, -1);
            part_queue_moby_for_glow(actor, 0, fighter_reset_to_idle);
        } else if (flags & 2) fighter_choose_action(actor);
        break;
    }
    switch (actor->state) {
    case JOBA_FIGHTER_ENTERS:
        if (moby_enters_state(actor)) {
            actor->command = 0;
            if (actor->next_seq != 0) anim_start_blended(actor, 0, 0, 0);
            actor->state_time = 0;
        }
        if (actor->command == 0 && data->idle_delay < actor->state_time) {
            if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 10);
            actor->command = 1;
        } else if (actor->command == 1) {
            if (arena_is_point_in_polygon(actor->parent, actor->position))
                moby_set_state(actor, JOBA_FIGHTER_WALKS_ABOUT, JOBA_FIGHTER_WAITS);
            moby_turn_toward_target_l01(actor, arena_get_center_point(actor->parent));
        }
        break;
    case JOBA_FIGHTER_GESTURES:
        if (moby_enters_state(actor)) {
            if (actor->next_seq != math_random_int_below(2) + 1)
                anim_start_blended(actor, math_random_int_below(2) + 1, 0, 10);
        }
        MobySpringTurn(actor, heading, &data->turn_rate, 0.001f, 0.01f, 0.1f);
        if (actor->anim_flags & MOBY_ANIM_ENDED) fighter_choose_action(actor);
        break;
    case JOBA_FIGHTER_COMES_CLOSER:
        if (moby_enters_state(actor)) {
            moby_set_controller_speed_limits(actor, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (actor->next_seq != 2) anim_start_blended(actor, 2, 0, 10);
        }
        moby_turn_toward_target_l01(actor, target);
        if (g_fighter_action_distance < distance) fighter_choose_action(actor);
        else if (distance < 2.7f) fighter_choose_action(actor);
        break;
    case JOBA_FIGHTER_RUNS:
        if (moby_enters_state(actor)) {
            moby_set_controller_speed_limits(actor, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 10);
            actor->state_time = 0;
        }
        if (data->aim_target == 0 && (g_level_frame_count_l11[0] & 0x3F) == (((s32)actor >> 8) & 0x3F)) {
            for (ids = g_moby_group_lists_l11[arena_get_group_index(actor->parent)];
                 (arena_get_group_index(actor->parent) & 0xFF) != 0xFF &&
                 arena_get_group_index(actor->parent) <= g_moby_group_count_l11[0] && ids != 0 &&
                 ((s16)ids[-1] >= 0 || ids == g_moby_group_lists_l11[arena_get_group_index(actor->parent)]); ids++) {
                entity = g_moby_pool_start_l11[0] + (*ids & 0x7FFF);
                if (entity == 0) break;
                if (entity->oclass == MOBY_CLASS_JOBA_COMBAT_ACTOR) continue;
                if (FastDiffRots(actor->rot[2], fast_arc_tan(entity->position[0] - actor->position[0],
                                                        entity->position[1] - actor->position[1])) < DEG(30) &&
                    vec_distance_squared_xy(actor->position, entity->position) < 20.0f) {
                    data->aim_target = entity;
                    break;
                }
            }
        } else if (data->aim_target == 0 || (data->aim_target->state == MOBY_FREE || (data->aim_target->state == MOBY_DELETED || data->aim_target->state < 2))) {
            data->aim_target = 0;
        }
        if (!joba_turn_toward_group_entity(actor)) {
            if (data->aim_target) joba_fighter_walk_dust(actor, data->aim_target->position);
            else joba_fighter_walk_dust(actor, target);
        }
        moby_transform_joint_to_world(actor, 1, scratch);
        joba_damage_objects_in_radius(actor, scratch, g_fighter_damage_radius, 0.0f, 100.0f, g_fighter_damage_param_a,
                          g_fighter_hit_param_a, g_fighter_hit_param_c, g_fighter_hit_param_e);
        if (distance < 2.7f && delta < DEG(20)) moby_set_state(actor, JOBA_FIGHTER_PUNCHES, -1);
        if (g_fighter_state_timeout < actor->state_time) moby_set_state(actor, JOBA_FIGHTER_COMES_CLOSER, -1);
        break;
    case JOBA_FIGHTER_CHARGES:
        if (moby_enters_state(actor)) {
            if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 10);
            data->move.braking = PER_SEC_SQ(25);
            moby_set_controller_speed_limits(actor, 0.006666667f, PER_SEC(12), DEG_PER_SEC_SQ(45), PER_SEC(DEG(22)));
        }
        if (data->aim_target == 0 && (g_level_frame_count_l11[0] & 0x3F) == (((s32)actor >> 8) & 0x3F)) {
            for (ids = g_moby_group_lists_l11[arena_get_group_index(actor->parent)];
                 (arena_get_group_index(actor->parent) & 0xFF) != 0xFF &&
                 arena_get_group_index(actor->parent) <= g_moby_group_count_l11[0] && ids != 0 &&
                 ((s16)ids[-1] >= 0 || ids == g_moby_group_lists_l11[arena_get_group_index(actor->parent)]); ids++) {
                entity = g_moby_pool_start_l11[0] + (*ids & 0x7FFF);
                if (entity == 0) break;
                if (entity->oclass == MOBY_CLASS_JOBA_COMBAT_ACTOR) continue;
                if (FastDiffRots(actor->rot[2], fast_arc_tan(entity->position[0] - actor->position[0],
                                                        entity->position[1] - actor->position[1])) < DEG(30) &&
                    vec_distance_squared_xy(actor->position, entity->position) < 20.0f) {
                    data->aim_target = entity;
                    break;
                }
            }
        } else if (data->aim_target == 0 || (data->aim_target->state == MOBY_FREE || (data->aim_target->state == MOBY_DELETED || data->aim_target->state < 2))) {
            data->aim_target = 0;
        }
        if (data->aim_target) {
            moby_turn_toward_target_l01(actor, data->aim_target->position);
            MobySpringTurn(actor, fast_arc_tan(data->aim_target->position[0] - actor->position[0],
                                        data->aim_target->position[1] - actor->position[1]), &data->turn_rate, 0.001f, 0.01f, 0.1f);
        } else {
            moby_turn_toward_target_l01(actor, target);
            MobySpringTurn(actor, heading, &data->turn_rate, 0.001f, 0.01f, 0.1f);
        }
        moby_transform_joint_to_world(actor, 1, scratch);
        joba_damage_objects_in_radius(actor, scratch, g_fighter_damage_radius, (float)data->info.attack_damage[0], 100.0f, g_fighter_damage_param_b,
                          g_fighter_hit_param_b, g_fighter_hit_param_c, g_fighter_hit_param_e);
        if (g_hero.damage_source_moby == actor) moby_set_state(actor, JOBA_FIGHTER_HAS_RAMMED, -1);
        if (DEG(22) < delta) moby_set_state(actor, JOBA_FIGHTER_STOPS_CHARGE, -1);
        break;
    case JOBA_FIGHTER_HAS_RAMMED:
        if (moby_enters_state(actor)) {
            if (actor->next_seq != 5) anim_start_blended(actor, 5, 0, 3);
            moby_set_controller_speed_limits(actor, PER_SEC_SQ(15), PER_SEC(2), DEG_PER_SEC_SQ(90), PER_SEC(DEG(45)));
        }
        scratch[0] = 4.0f * FastCos(actor->rot[2]);
        scratch[1] = 4.0f * FastSin(actor->rot[2]);
        scratch[2] = 0.0f;
        FastVecAdd(scratch, actor->position, scratch);
        moby_turn_toward_target_l01(actor, scratch);
        moby_transform_joint_to_world(actor, 1, hit);
        joba_damage_objects_in_radius(actor, hit, g_fighter_damage_radius, (float)data->info.attack_damage[0], 100.0f, g_fighter_damage_param_b,
                          g_fighter_hit_param_b, g_fighter_hit_param_d, g_fighter_hit_param_f);
        if (actor->anim_flags & MOBY_ANIM_ENDED) moby_set_state(actor, JOBA_FIGHTER_STOPS_CHARGE, -1);
        break;
    case JOBA_FIGHTER_STOPS_CHARGE:
        if (moby_enters_state(actor)) {
            if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 10);
        }
        scratch[0] = 4.0f * FastCos(actor->rot[2]);
        scratch[1] = 4.0f * FastSin(actor->rot[2]);
        scratch[2] = 0.0f;
        FastVecAdd(scratch, actor->position, scratch);
        moby_turn_toward_target_l01(actor, scratch);
        MobySpringTurn(actor, heading, &data->turn_rate, 0.001f, 0.01f, 0.1f);
        moby_transform_joint_to_world(actor, 1, hit);
        joba_damage_objects_in_radius(actor, hit, g_fighter_damage_radius, 0.0f, 100.0f, g_fighter_damage_param_a,
                          g_fighter_hit_param_a, g_fighter_hit_param_c, g_fighter_hit_param_e);
        if (actor->anim_flags & MOBY_ANIM_ENDED) fighter_choose_action(actor);
        break;
    case JOBA_FIGHTER_PUNCHES:
        if (moby_enters_state(actor)) {
            if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, 5);
        }
        if (actor->seq == 6 && animationFrame >= 10.0f && animationFrame <= 15.0f)
            coll_test_hit_at_bone(actor, 1, 1.0f, (float)data->info.damage, 1, 1.0f, 0, 1, 0);
        if (actor->anim_flags & MOBY_ANIM_ENDED) {
            if (distance < 2.7f && delta < DEG(20)) moby_set_state(actor, JOBA_FIGHTER_PUNCHES, -1);
            else fighter_choose_action(actor);
        }
        break;
    case 12:
        if (actor->anim_flags & MOBY_ANIM_ENDED) fighter_choose_action(actor);
        break;
    }
    fighter_count_frame_check_contact(actor);
}
