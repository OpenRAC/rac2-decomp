#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Separate unit for GP-relative tuning and the state-machine jump table.
 * Unsplit GCSE edges share the goal pointer; disabling CSE jump following retains
 * the nullable target checks on frames when the group search is skipped.
 */


typedef Moby ActorObject;
typedef struct {
    char pad00[0x34];
    u8 meleeDamage;
    u8 contactDamage;
    char pad36[0x50 - 0x36];
    char contact[0x10];
    char pad60[0x124 - 0x60];
    float step;
    char pad128[0x230 - 0x128];
    float goal[4];
    Moby *target;
    s32 group;
    float turnRate;
    s32 field24C;
    Moby *aimTarget;
    s16 field254;
    s16 attached;
    s16 idleDelay;
} ActorState;

extern s32 g_arena_progress_level[] __attribute__((sda));
extern Moby *g_moby_l11_table[] __attribute__((sda));
extern s32 g_tribe_group_limit[] __attribute__((sda));
extern u16 *g_group_id_lists[];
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
extern void moby_set_state(void *, int, int);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern float vec_distance_squared_xy(void *, void *);
extern float math_random_float_range(float, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void anim_start_blended(void *, int, int, int);
extern float moby_get_anim_value(void *);
extern float FastDiffRots(float, float);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern char *arena_get_center_point(void *);
extern int arena_is_point_in_polygon(void *, void *);
extern int arena_get_group_index(void *);
extern int math_random_int_below(int);
extern void fighter_pick_goal_near_target(void *, void *);
extern int moby_l01_turn_toward_target(void *, void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void moby_set_anim_type_three(void *, int, int);
extern void part_queue_moby_for_glow(void *, int, void (*)(char *));
extern void fighter_choose_action(void *);
extern void fighter_reset_to_idle(char *);
extern void fighter_update_contacts(void *);
extern void fighter_count_frame_check_contact(void *);
extern int joba_turn_toward_group_entity(void *);
extern void joba_fighter_walk_dust(void *, void *);
extern float MobySpringTurn(void *, float, float, float, float *, float);
extern void moby_transform_joint_to_world(void *, int, void *);
extern void joba_damage_objects_in_radius(void *, int, float, float, float, float, float, float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern int coll_test_hit_at_bone(void *, float, float, int, int, float, int, int, int);

/* Per-frame update of the Joba fighter (moby class 3577): it walks toward its goal or the player, charges, and swings at close range. */
void UpdateJobaCombatActor(Moby *actor)
{
    ActorState *data = actor->pvars;
    float target[4];
    float scratch[4];
    float hit[4];
    float distance, heading, delta, animationFrame;
    int flags, secondaryState;
    u16 *ids;
    Moby *entity;

    if (actor->state == 1) return;
    fighter_update_contacts(actor);
    if (actor->state == 1) return;
    if (data->attached == 0) {
        data->target = 0;
        if (actor->behavior == 3) moby_set_state(actor, 4, 2);
    }
    animationFrame = moby_get_anim_value(actor);
    if (data->target) {
        *(VecQuad *)target = *(VecQuad *)(data->target->position);
        heading = fast_arc_tan(data->target->position[0] - actor->position[0],
                                data->target->position[1] - actor->position[1]);
    } else {
        *(VecQuad *)target = *(VecQuad *)&g_hero.motion;
        heading = fast_arc_tan(g_hero.motion.pos[0] - actor->position[0],
                                g_hero.motion.pos[1] - actor->position[1]);
    }
    delta = FastDiffRots(actor->rot[2], heading);
    distance = vec_distance_xy(actor->position, target);
    /* The entry substate also selects the initial walking animation. */
    secondaryState = actor->behavior;
    switch (secondaryState) {
    case 2:
        if (flag_set_second_pending(actor)) {
            actor->anim_speed = math_random_float_range(0.5f, 1.25f);
            moby_set_controller_speed_limits(actor, 0.00222222228f, 0.0666666701f, 0.00116355298f, 0.104719773f);
            if (actor->next_seq != secondaryState) anim_start_blended(actor, 2, 0, 10);
            actor->command = 0;
            fighter_pick_goal_near_target(actor, arena_get_center_point(actor->parent));
            actor->state_time = 10000;
        }
        if (actor->command == 1 && actor->state_time >= 301) {
            if (actor->next_seq) anim_start_blended(actor, 0, 0, 10);
            actor->state_time = math_random_int_below(100);
        }
        if (data->attached) {
            actor->anim_speed = 1.0f;
            moby_set_state(actor, 5, 3);
        }
        if (actor->command == 0 && vec_distance_xy(actor->position, data->goal) < 0.5f)
            actor->command = 1;
        else moby_l01_turn_toward_target(actor, data->goal);
        break;
    case 3:
        break;
    case 4:
        flags = moby_dispatch_action_by_kind(actor, data->contact);
        if (flags & 1) {
            moby_set_anim_type_three(actor, 0, -1);
            part_queue_moby_for_glow(actor, 0, fighter_reset_to_idle);
        } else if (flags & 2) fighter_choose_action(actor);
        break;
    }
    switch (actor->state) {
    case 3:
        if (flag_set_first_pending(actor)) {
            actor->command = 0;
            if (actor->next_seq != 0) anim_start_blended(actor, 0, 0, 0);
            actor->state_time = 0;
        }
        if (actor->command == 0 && data->idleDelay < actor->state_time) {
            if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 10);
            actor->command = 1;
        } else if (actor->command == 1) {
            if (arena_is_point_in_polygon(actor->parent, actor->position))
                moby_set_state(actor, 4, 2);
            moby_l01_turn_toward_target(actor, arena_get_center_point(actor->parent));
        }
        break;
    case 5:
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != math_random_int_below(2) + 1)
                anim_start_blended(actor, math_random_int_below(2) + 1, 0, 10);
        }
        MobySpringTurn(actor, heading, 0.001f, 0.01f, &data->turnRate, 0.1f);
        if (actor->anim_flags & 2) fighter_choose_action(actor);
        break;
    case 6:
        if (flag_set_first_pending(actor)) {
            moby_set_controller_speed_limits(actor, 0.00222222228f, 0.0666666701f, 0.00116355298f, 0.104719773f);
            if (actor->next_seq != 2) anim_start_blended(actor, 2, 0, 10);
        }
        moby_l01_turn_toward_target(actor, target);
        if (g_fighter_action_distance < distance) fighter_choose_action(actor);
        else if (distance < 2.7f) fighter_choose_action(actor);
        break;
    case 7:
        if (flag_set_first_pending(actor)) {
            moby_set_controller_speed_limits(actor, 0.00333333341f, 0.100000009f, 0.00116355298f, 0.104719773f);
            if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 10);
            actor->state_time = 0;
        }
        if (data->aimTarget == 0 && (g_arena_progress_level[0] & 0x3F) == (((s32)actor >> 8) & 0x3F)) {
            for (ids = g_group_id_lists[arena_get_group_index(actor->parent)];
                 (arena_get_group_index(actor->parent) & 0xFF) != 0xFF &&
                 arena_get_group_index(actor->parent) <= g_tribe_group_limit[0] && ids != 0 &&
                 ((s16)ids[-1] >= 0 || ids == g_group_id_lists[arena_get_group_index(actor->parent)]); ids++) {
                entity = g_moby_l11_table[0] + (*ids & 0x7FFF);
                if (entity == 0) break;
                if (entity->oclass == 0xDF9) continue;
                if (FastDiffRots(actor->rot[2], fast_arc_tan(entity->position[0] - actor->position[0],
                                                        entity->position[1] - actor->position[1])) < 0.52359885f &&
                    vec_distance_squared_xy(actor->position, entity->position) < 20.0f) {
                    data->aimTarget = entity;
                    break;
                }
            }
        } else if (data->aimTarget == 0 || (data->aimTarget->state == 0xFE || (data->aimTarget->state == 0xFD || data->aimTarget->state < 2))) {
            data->aimTarget = 0;
        }
        if (!joba_turn_toward_group_entity(actor)) {
            if (data->aimTarget) joba_fighter_walk_dust(actor, data->aimTarget->position);
            else joba_fighter_walk_dust(actor, target);
        }
        moby_transform_joint_to_world(actor, 1, scratch);
        joba_damage_objects_in_radius(actor, (int)scratch, g_fighter_damage_radius, 0.0f, 100.0f, g_fighter_damage_param_a,
                          g_fighter_hit_param_a, g_fighter_hit_param_c, g_fighter_hit_param_e);
        if (distance < 2.7f && delta < 0.3490659f) moby_set_state(actor, 11, -1);
        if (g_fighter_state_timeout < actor->state_time) moby_set_state(actor, 6, -1);
        break;
    case 9:
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 10);
            data->step = 0.0069444445f;
            moby_set_controller_speed_limits(actor, 0.00666666683f, 0.200000018f, 0.000218166184f, 0.00639954163f);
        }
        if (data->aimTarget == 0 && (g_arena_progress_level[0] & 0x3F) == (((s32)actor >> 8) & 0x3F)) {
            for (ids = g_group_id_lists[arena_get_group_index(actor->parent)];
                 (arena_get_group_index(actor->parent) & 0xFF) != 0xFF &&
                 arena_get_group_index(actor->parent) <= g_tribe_group_limit[0] && ids != 0 &&
                 ((s16)ids[-1] >= 0 || ids == g_group_id_lists[arena_get_group_index(actor->parent)]); ids++) {
                entity = g_moby_l11_table[0] + (*ids & 0x7FFF);
                if (entity == 0) break;
                if (entity->oclass == 0xDF9) continue;
                if (FastDiffRots(actor->rot[2], fast_arc_tan(entity->position[0] - actor->position[0],
                                                        entity->position[1] - actor->position[1])) < 0.52359885f &&
                    vec_distance_squared_xy(actor->position, entity->position) < 20.0f) {
                    data->aimTarget = entity;
                    break;
                }
            }
        } else if (data->aimTarget == 0 || (data->aimTarget->state == 0xFE || (data->aimTarget->state == 0xFD || data->aimTarget->state < 2))) {
            data->aimTarget = 0;
        }
        if (data->aimTarget) {
            moby_l01_turn_toward_target(actor, data->aimTarget->position);
            MobySpringTurn(actor,
                          fast_arc_tan(data->aimTarget->position[0] - actor->position[0],
                                        data->aimTarget->position[1] - actor->position[1]),
                          0.001f, 0.01f, &data->turnRate, 0.1f);
        } else {
            moby_l01_turn_toward_target(actor, target);
            MobySpringTurn(actor, heading, 0.001f, 0.01f, &data->turnRate, 0.1f);
        }
        moby_transform_joint_to_world(actor, 1, scratch);
        joba_damage_objects_in_radius(actor, (int)scratch, g_fighter_damage_radius, (float)data->contactDamage, 100.0f, g_fighter_damage_param_b,
                          g_fighter_hit_param_b, g_fighter_hit_param_c, g_fighter_hit_param_e);
        if (g_hero.damage_source_moby == actor) moby_set_state(actor, 10, -1);
        if (0.38397247f < delta) moby_set_state(actor, 8, -1);
        break;
    case 10:
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != 5) anim_start_blended(actor, 5, 0, 3);
            moby_set_controller_speed_limits(actor, 0.00416666688f, 0.0333333351f, 0.000436332368f, 0.0130899716f);
        }
        scratch[0] = 4.0f * FastCos(actor->rot[2]);
        scratch[1] = 4.0f * FastSin(actor->rot[2]);
        scratch[2] = 0.0f;
        FastVecAdd(scratch, actor->position, scratch);
        moby_l01_turn_toward_target(actor, scratch);
        moby_transform_joint_to_world(actor, 1, hit);
        joba_damage_objects_in_radius(actor, (int)hit, g_fighter_damage_radius, (float)data->contactDamage, 100.0f, g_fighter_damage_param_b,
                          g_fighter_hit_param_b, g_fighter_hit_param_d, g_fighter_hit_param_f);
        if (actor->anim_flags & 2) moby_set_state(actor, 8, -1);
        break;
    case 8:
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 10);
        }
        scratch[0] = 4.0f * FastCos(actor->rot[2]);
        scratch[1] = 4.0f * FastSin(actor->rot[2]);
        scratch[2] = 0.0f;
        FastVecAdd(scratch, actor->position, scratch);
        moby_l01_turn_toward_target(actor, scratch);
        MobySpringTurn(actor, heading, 0.001f, 0.01f, &data->turnRate, 0.1f);
        moby_transform_joint_to_world(actor, 1, hit);
        joba_damage_objects_in_radius(actor, (int)hit, g_fighter_damage_radius, 0.0f, 100.0f, g_fighter_damage_param_a,
                          g_fighter_hit_param_a, g_fighter_hit_param_c, g_fighter_hit_param_e);
        if (actor->anim_flags & 2) fighter_choose_action(actor);
        break;
    case 11:
        if (flag_set_first_pending(actor)) {
            if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, 5);
        }
        if (actor->seq == 6 && animationFrame >= 10.0f && animationFrame <= 15.0f)
            coll_test_hit_at_bone(actor, 1.0f, (float)data->meleeDamage, 1, 1, 1.0f, 0, 1, 0);
        if (actor->anim_flags & 2) {
            if (distance < 2.7f && delta < 0.3490659f) moby_set_state(actor, 11, -1);
            else fighter_choose_action(actor);
        }
        break;
    case 12:
        if (actor->anim_flags & 2) fighter_choose_action(actor);
        break;
    }
    fighter_count_frame_check_contact(actor);
}
