#include "names.h"
/* tribesman_update_l04_pal, the PAL copy of tribesman_update_l04: the same C, with the turn and speed
 * constants, animation blends and timers rescaled for 50 Hz.
 */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/barlow_tribesman.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/collision.h"

extern u8 g_tribesman_flag[];
extern u8 *g_paths_l04[];
extern u16 *g_moby_group_lists_l04[];
extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern int g_moby_group_count_l04 __attribute__((sda));
extern int tribesman_update_common_pal(u8 *);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern int moby_step_controller_pal(void *, void *, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern int linked_part_consume_timer(char *);
extern void SetDeathBits_pal(void *, int, int);
extern void enemy_update_wander_heading_pal(void *, void *, void *);
extern int path_follow_nodes_pal(char *, char *);
struct family_27f9_object;
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern int enemy_walk_toward_target_l04_pal(u8 *, void *, float, float, float, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern void enemy_tick_timers_blend_pal(char *);

/* Updates the beast's rider mode, route following and close-range action states. */
void tribesman_update_l04_pal(Moby *object)
{
    Vec4 offset, target, lateral;
    BarlowTribesmanVars *state;
    u8 *other, *route;
    Moby *entity;
    Moby *linked;
    u16 *ids;
    float oldHeight = object->position[2];
    float distance, angle, turn, nearest, firstDistance, lastDistance;
    int i, selected, random, animation;
    u32 dispatch;
    state = object->pvars;
    if (tribesman_update_common_pal(object)) { DeleteMoby(object); return; }
    switch (object->behavior) {
    case BARLOW_TRIBESMAN_IS_CALM:
        if (moby_enters_behavior(object))
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(6)), 0.060000002f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if ((state->sees_near == 1 || (state->is_rider != 0 && state->zone == 2)) &&
            math_fabs(state->aim.moby->position[2] - object->position[2]) < 2.0f) {
            if (fast_dec_word_timer(&state->timer_2B0)) {
                g_tribesman_flag[0] = 1;
                if (state->escape_path != -1) {
                    if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                    moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_ESCAPE_PATH, BARLOW_TRIBESMAN_FIGHTS);
                } else if (state->leads_attack == 1) {
                    if (object->next_seq != 31) anim_start_blended_pal(object, 31, 0, PAL_FRAMES(math_random_int_range(10, 20)));
                    moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_FIGHTS);
                } else {
                    state->damage_taken = 1;
                    if (math_random_int_below(3) == 1) {
                        if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
                        moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_WARNS);
                    } else {
                        if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                        moby_set_state(object, BARLOW_TRIBESMAN_COMES_CLOSER, BARLOW_TRIBESMAN_WARNS);
                    }
                }
                break;
            }
        }
        if (state->was_hit != 0) {
            if (state->start_path != -1 && state->start_path_count == 1) {
                if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, PAL_FRAMES(math_random_int_range(5, 15)));
                moby_set_state(object, BARLOW_TRIBESMAN_STARTS_PATH, -1);
            } else if (state->start_path != -1 && state->start_path_count > 1) {
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, PAL_FRAMES(math_random_int_range(5, 15)));
                moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_START_PATH, -1);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
            } else {
                object->behavior = BARLOW_TRIBESMAN_IS_ALERT;
                if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, 17);
            }
            if ((u32)((u16)state->zone - 1) < 2 && math_fabs(state->aim.moby->position[2] - object->position[2]) < 2.0f) {
                if (state->escape_path != -1) {
                    if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                    moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_ESCAPE_PATH, BARLOW_TRIBESMAN_FIGHTS);
                } else if (state->leads_attack == 1) {
                    if (object->next_seq != 31) anim_start_blended_pal(object, 31, 0, PAL_FRAMES(math_random_int_range(10, 20)));
                    moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_FIGHTS);
                } else {
                    state->damage_taken = 1;
                    if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
                    moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_WARNS);
                }
            }
            state->was_hit = 0;
        }
        break;
    case BARLOW_TRIBESMAN_IS_ALERT:
        if (moby_enters_behavior(object)) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            state->effect_size = 6.0f; state->target_effect_size = 6.0f;
        }
        if (state->sees_near != 1 && state->sees_far != 1) break;
        state->move.flags &= ~0x10;
        if (state->escape_path != -1) {
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_ESCAPE_PATH, BARLOW_TRIBESMAN_FIGHTS);
            selected = 0; nearest = 100.0f;
            for (i = 0; i < *(int *)g_paths_l04[state->escape_path]; i++) {
                float d = vec_distance_xy(object->position, g_paths_l04[state->escape_path] + 0x10 + i * 16);
                if (d < nearest) { nearest = d; selected = i; }
            }
            path_set_follower_nodes(object, g_paths_l04[state->escape_path], -1, selected);
        } else if (state->leads_attack == 1) {
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_CHASES, BARLOW_TRIBESMAN_FIGHTS);
        } else {
            state->damage_taken = 1;
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_WARNS);
        }
        break;
    case BARLOW_TRIBESMAN_FIGHTS:
        if (moby_enters_behavior(object))
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (state->sees_near == 1 || state->sees_far == 1 || state->is_rider != 0) break;
        random = math_random_int_below(4);
        if (random == 0) {
            if (object->next_seq != 25) anim_start_blended_pal(object, 25, 0, PAL_FRAMES(math_random_int_range(10, 20)));
        } else if (random == 1) {
            if (object->next_seq != 17) anim_start_blended_pal(object, 17, 0, PAL_FRAMES(math_random_int_range(20, 30)));
        } else if (random == 2) {
            if (object->next_seq != 30) anim_start_blended_pal(object, 30, 0, PAL_FRAMES(math_random_int_range(20, 30)));
        } else if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, PAL_FRAMES(math_random_int_range(20, 30)));
        moby_set_state(object, BARLOW_TRIBESMAN_STANDS, BARLOW_TRIBESMAN_IS_ALERT);
        break;
    case BARLOW_TRIBESMAN_WAS_HIT:
        if (state->info.health > 0.0f) {
            u8 *position = object->position;
            angle = fast_arc_tan(state->aim.moby->position[0] - object->position[0], state->aim.moby->position[1] - object->position[1]);
            moby_step_controller_pal(object, position, angle);
        }
        dispatch = moby_update_hit_reaction(object, &state->reaction.fade.timer);
        if (dispatch & 1) { SetDeathBits_pal(object, 0, 3); part_queue_moby_for_glow(object, 0, 0); return; }
        if (dispatch & 2) {
            state->info.hit_timer = 0;
            if ((state->sees_near == 1 || state->sees_far == 1) && math_fabs(state->aim.moby->position[2] - object->position[2]) < 2.0f) {
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_CHASES, BARLOW_TRIBESMAN_FIGHTS);
                if (state->info.hit_kind != 10) break;
                if (object->next_seq != 14) anim_start_blended_pal(object, 14, 9, 3);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(object, BARLOW_TRIBESMAN_HITS, BARLOW_TRIBESMAN_FIGHTS);
            } else if (state->start_path != -1) {
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, PAL_FRAMES(math_random_int_range(5, 15)));
                moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_START_PATH, BARLOW_TRIBESMAN_IS_CALM);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
            } else {
                if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_STANDS, BARLOW_TRIBESMAN_IS_ALERT);
                state->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
            }
        }
        break;
    case BARLOW_TRIBESMAN_WARNS:
        if (moby_enters_behavior(object))
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (state->leads_attack == 1) {
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_CHASES, BARLOW_TRIBESMAN_FIGHTS);
        }
        if (state->sees_near == 1 || state->sees_far == 1) break;
        random = math_random_int_below(4);
        if (random == 0) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
        } else if (random == 1) {
            if (object->next_seq != 17) anim_start_blended_pal(object, 17, 0, 17);
        } else if (random == 2) {
            if (object->next_seq != 30) anim_start_blended_pal(object, 30, 0, 17);
        } else if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, 17);
        moby_set_state(object, BARLOW_TRIBESMAN_STANDS, BARLOW_TRIBESMAN_IS_ALERT);
        break;
    case BARLOW_TRIBESMAN_RIDES:
        if (state->child_288) moby_copy_joint_transform_to_object(object, state->child_288, 1, 0);
        linked = state->linked;
        vec_copy(object->position, linked->position);
        vec_copy(object->rot, linked->rot);
        {
            Moby *rider = state->child_290;
            vec_copy(rider->position, object->position);
            vec_copy(rider->rot, object->rot);
            vec_copy(rider->position, object->position);
            rider->position[2] += 0.65f;
        }
        if (state->can_attack == 0) {
            part_spawn_explosion_with_sparks_pal(object, state->child_288->position, -1, 0.5f, 3.0f);
            if (state->child_288) { DeleteMoby(state->child_288); state->child_288 = 0; }
            DeleteMoby(state->child_290);
            ((BarlowTribesmanVars *)state->linked->pvars)->child_2AC = 0;
            moby_set_state(object, BARLOW_TRIBESMAN_JUMPS_OFF, BARLOW_TRIBESMAN_FALLS_OFF);
        } else if (linked_part_consume_timer(object)) {
            part_spawn_explosion_with_sparks_pal(object, state->child_288->position, -1, 0.5f, 3.0f);
            if (state->child_288) { DeleteMoby(state->child_288); state->child_288 = 0; }
            DeleteMoby(state->child_290);
            ((BarlowTribesmanVars *)state->linked->pvars)->child_2AC = 0;
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, 0);
            moby_set_state(object, BARLOW_TRIBESMAN_IS_THROWN_OFF, BARLOW_TRIBESMAN_FALLS_OFF);
        }
        break;
    case BARLOW_TRIBESMAN_FALLS_OFF:
        if (moby_enters_behavior(object)) {
            state->child_2AC = CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if (!(void *)state->child_2AC) { DeleteMoby(object); return; }
            (((u8 *)(void *)state->child_2AC))[0x30] = object->update_dist; state->child_2AC->draw_dist = (u16)object->draw_dist;
            (((u8 *)(void *)state->child_2AC))[0x31] = 1; *(unsigned long *)(((u8 *)(void *)state->child_2AC) + 0x38) = object->light;
            refresh_moby_spatial_bounds(state->child_2AC); state->child_2AC->collision = 0;
            moby_copy_joint_transform_to_object(object, state->child_2AC, 3, 0);
            state->damage_taken = 1; object->rot[0] = 0; object->rot[1] = 0;
            euler_rotation_basis(object->rot_rows, object->rot);
        }
        break;
    }
    switch (object->state) {
    case BARLOW_TRIBESMAN_SITS:
        break;
    case BARLOW_TRIBESMAN_JUMPS_OFF:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (state->info.health > 0.0f) {
                state->move.flags &= ~0x10; object->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
                object->collision = object->pclass->collision;
                moby_set_state(object, BARLOW_TRIBESMAN_STANDS, BARLOW_TRIBESMAN_IS_ALERT);
                if (state->attack_delay < 250) state->attack_delay = PAL_FRAMES(math_random_int_range(480, 600));
                if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            } else {
                SetDeathBits_pal(object, 0, 3); part_queue_moby_for_glow(object, 0, 0); return;
            }
        }
        {
            float dist = moby_get_anim_value(object);
            if (dist >= 10.0f) object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
            if (dist >= 1.5f && dist <= 17.0f) {
                u8 *pos = object->position;
                state->move.flags |= 0x10;
                offset.f[0] = FastCos(object->rot[2] + DEG(180)) * 0.15f;
                offset.f[1] = FastSin(object->rot[2] + DEG(180)) * 0.15f;
                offset.f[2] = 0;
                FastVecAdd(&target, pos, &offset);
                lateral.f[0] = FastCos(object->rot[2] + DEG(90)) * 0.05f;
                lateral.f[1] = FastSin(object->rot[2] + DEG(90)) * 0.05f;
                lateral.f[2] = 0;
                FastVecAdd(&target, pos, &lateral);
                moby_move_over_ground(object, pos, &target, 0.5f, 0.55f, 0.5f, DEG(30), 0);
            }
        }
        break;
    case BARLOW_TRIBESMAN_IS_THROWN_OFF:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (state->info.health > 0.0f) {
                state->move.flags &= ~0x10; object->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
                object->collision = object->pclass->collision;
                moby_set_state(object, BARLOW_TRIBESMAN_STANDS, BARLOW_TRIBESMAN_IS_ALERT);
                if (state->attack_delay < 250) state->attack_delay = PAL_FRAMES(math_random_int_range(480, 600));
                if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            } else {
                SetDeathBits_pal(object, 0, 3); part_queue_moby_for_glow(object, 0, 0); return;
            }
        }
        {
            float dist = moby_get_anim_value(object);
            if (dist >= 10.0f) object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
            if (dist >= 1.5f && dist <= 17.0f) {
                u8 *pos = object->position;
                state->move.flags |= 0x10;
                offset.f[0] = FastCos(object->rot[2] + DEG(180)) * 0.15f;
                offset.f[1] = FastSin(object->rot[2] + DEG(180)) * 0.15f;
                offset.f[2] = 0;
                target.f[0] = FastCos(object->rot[2] + DEG(90)) * 0.05f;
                target.f[1] = FastSin(object->rot[2] + DEG(90)) * 0.05f;
                target.f[2] = 0; lateral.q = *(VecQuad *)pos;
                FastVecAdd(&lateral, pos, &target);
                FastVecAdd(&lateral, pos, &offset);
                moby_move_over_ground(object, pos, &lateral, 0.5f, 0.55f, 0.5f, DEG(30), 0);
            }
        }
        break;
    case BARLOW_TRIBESMAN_ROAMS:
        if (state->target_effect_size > 0.2f) {
            fast_dec_word_timer(&state->timer);
            animation = object->next_seq;
            if ((animation != 13 && animation != 10) || (animation == 10 && state->timer != 0)) {
                if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 12);
            }
            if (state->timer > 17)
                ApproachValue((float *)(&state->wander_speed), 0.060000002f, PAL_ACCEL(PER_SEC_SQ(3)));
            else
                ApproachValue((float *)(&state->wander_speed), PAL_SPEED(0.0f), PAL_ACCEL(PER_SEC_SQ(3)));
            if (object->next_seq == 13) {
                if (state->timer == 0) anim_start_blended_pal(object, 10, 0, 10);
                enemy_update_wander_heading_pal(object, state->wander, &state->move.radius);
            } else if (object->next_seq == 10 && (object->anim_flags & MOBY_ANIM_ENDED)) {
                state->timer = math_random_int_range(100, 583);
                if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 10);
            }
        }
        break;
    case BARLOW_TRIBESMAN_TALKS:
        if (state->seat == 3) {
            float limit = DEG(90);
            angle = fast_arc_tan(state->mount->position[0] - object->position[0], state->mount->position[1] - object->position[1]);
            turn = fast_subtract_rotations(angle, object->rot[2]);
            if (moby_is_switched_on(object)) turn = -turn;
            if (turn > limit) turn = limit;
            else if (turn < -limit) turn = -limit;
            state->joint_turn.goal[2] = turn;
        }
        if (state->seat == 1 && object->seq == 28 && math_random_int_below(200) == 1) {
            if (object->next_seq != 27) anim_start_blended_pal(object, 27, 0, 25);
            if (math_random_int_below(3) == 1 && object->next_seq != 26) anim_start_blended_pal(object, 26, 0, 25);
        }
        if ((u32)(object->seq - 26) < 2 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 29) anim_start_blended_pal(object, 29, 0, 25);
            if (state->mount->oclass == MOBY_CLASS_TRIBESMAN) {
                ((BarlowTribesmanVars *)state->mount->pvars)->seat = 1; state->seat = 2;
            }
        }
        if (object->seq == 29 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 30) anim_start_blended_pal(object, 30, 0, 25);
            if (state->seat == 1 && object->next_seq != 28) anim_start_blended_pal(object, 28, 0, 25);
            if (state->seat == 3) {
                ids = g_moby_group_lists_l04[object->group];
                for (;;) {
                    entity = &g_moby_pool_start_l04[*ids & 0x7FFF];
                    if ((s8)entity->state >= 0 && entity->oclass == MOBY_CLASS_TRIBESMAN &&
                        ((BarlowTribesmanVars *)(g_moby_pool_start_l04[*ids & 0x7FFF].pvars))->seat == 1) {
                        state->mount = &g_moby_pool_start_l04[*ids & 0x7FFF];
                        break;
                    }
                    if ((s16)*ids++ < 0) break;
                }
            }
        }
        if (state->seat == 1 && object->seq == 30 && object->next_seq != 29) anim_start_blended_pal(object, 29, 0, 17);
        if (state->seat == 3 && (((u8 *)state->mount))[0x42] == 29 && object->next_seq != 29) anim_start_blended_pal(object, 29, 0, 29);
        break;
    case BARLOW_TRIBESMAN_STARTS_PATH:
        state->damage_taken = 1;
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_START_PATH, -1);
            if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 25);
            state->damage_taken = 0;
        }
        break;
    case BARLOW_TRIBESMAN_FOLLOWS_START_PATH:
        if (path_follow_nodes_pal(object, g_paths_l04[state->start_path])) {
            moby_set_state(object, BARLOW_TRIBESMAN_ENDS_PATH, -1);
            if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, 17);
        }
        break;
    case BARLOW_TRIBESMAN_ENDS_PATH:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(6)), 0.060000002f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (moby_count_group_not_in_state(object->group, -1) > 1) {
                state->mount = (u8 *)moby_find_linked_object(object);
                moby_set_state(object, BARLOW_TRIBESMAN_TURNS_TO_GROUP, -1);
                if (object->next_seq != 28) anim_start_blended_pal(object, 28, 0, 25);
                state->seat = 1;
                if ((((u8 *)state->mount))[0x42] == 28) {
                    if (object->next_seq != 30) anim_start_blended_pal(object, 30, 0, 25);
                    state->seat = 2;
                }
            }
        }
        break;
    case BARLOW_TRIBESMAN_TURNS_TO_GROUP: {
        u8 *position = object->position;
        angle = fast_arc_tan(state->mount->position[0] - object->position[0], state->mount->position[1] - object->position[1]);
        moby_step_controller_pal(object, position, angle);
        angle = fast_arc_tan(state->mount->position[0] - object->position[0], state->mount->position[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) < DEG(5)) moby_set_state(object, BARLOW_TRIBESMAN_TALKS, -1);
        break;
    }
    case BARLOW_TRIBESMAN_STANDS:
        if (state->target_effect_size > 0.2f) {
            moby_turn_toward_position(object, (float *)(void *)state->aim.moby, &state->brake, 0.001f, 0.01f, 0.1f);
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                if (object->next_seq != 22) anim_start_blended_pal(object, 22, 0, 17);
                moby_set_state(object, BARLOW_TRIBESMAN_WANDERS, -1); state->move.flags |= 0x10;
                if (state->wander_path != -1) vec_copy(state->wander, g_paths_l04[state->wander_path] + 0x10);
            }
        }
        break;
    case BARLOW_TRIBESMAN_WANDERS:
        moby_turn_toward_position(object, (float *)(void *)state->aim.moby, &state->brake, 0.001f, 0.01f, 0.1f);
        moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        moby_turn_toward_target_l01_pal((char *)object, state->wander);
        if (vec_distance_xy(object->position, state->wander) < 2.0f) {
            state->move.flags &= ~0x10; moby_set_state(object, BARLOW_TRIBESMAN_ENDS_WANDER, -1);
            if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, 17);
            if (state->wander_path != -1) moby_set_state(object, BARLOW_TRIBESMAN_PAUSES, -1);
        }
        break;
    case BARLOW_TRIBESMAN_FOLLOWS_WANDER_PATH:
        moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(6)), 0.060000002f, PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if (path_follow_nodes_pal((char *)object, g_paths_l04[state->wander_path])) {
            moby_set_state(object, BARLOW_TRIBESMAN_PAUSES, -1);
            if (object->next_seq != 24) anim_start_blended_pal(object, 24, 0, 17);
        }
        break;
    case BARLOW_TRIBESMAN_PAUSES:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            route = g_paths_l04[state->wander_path];
            firstDistance = vec_distance_xy(object->position, route + 0x10);
            lastDistance = vec_distance_xy(object->position, route + *(int *)route * 16);
            if (lastDistance < firstDistance) path_set_follower_nodes(object, g_paths_l04[state->wander_path], 0, *(int *)route - 1);
            else path_set_follower_nodes(object, g_paths_l04[state->wander_path], *(int *)route - 1, 0);
            moby_set_state(object, BARLOW_TRIBESMAN_FOLLOWS_WANDER_PATH, -1);
            if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 17);
        }
        break;
    case BARLOW_TRIBESMAN_CHASES:
        if (vec_distance_xy(object->position, state->aim.moby->position) < 5.0f && state->info.health > 1.0f) {
            state->damage_taken = 1;
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_set_state(object, BARLOW_TRIBESMAN_CHARGES, -1);
            if (object->next_seq != 22) anim_start_blended_pal(object, 22, 0, 8);
            break;
        }
        if (vec_distance_xy(object->position, state->aim.moby->position) < 2.5f) {
            angle = fast_arc_tan(state->aim.position[0] - object->position[0], state->aim.position[1] - object->position[1]);
            if (FastDiffRots(object->rot[2], angle) < DEG(20)) {
                if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 8);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(object, BARLOW_TRIBESMAN_HITS, BARLOW_TRIBESMAN_FIGHTS);
                break;
            }
        }
        if (vec_distance_xy(object->position, state->aim.moby->position) < 2.5f) {
            angle = fast_arc_tan(state->aim.moby->position[0] - object->position[0], state->aim.moby->position[1] - object->position[1]);
            moby_step_controller_pal(object, object->position, angle);
            break;
        }
        if (state->uses_route != 0) {
            if (enemy_walk_toward_target_l04_pal(object, state->aim.position, object->rot[2], 7.0f, 0.25f, state->margin) &&
                object->group <= g_moby_group_count_l04 && moby_count_group_not_in_state(object->group, -1) > 1) {
                u16 *list = g_moby_group_lists_l04[object->group];
                do {
                    other = *(u8 **)((u8 *)g_moby_pool_start_l04 + ((*list & 0x7FFF) << 8) + 0x68);
                    if (*(int *)(other + 0x2A4) == 0) {
                        firstDistance = vec_distance_xy(object->position, state->aim.moby->position);
                        lastDistance = vec_distance_xy(object->position, state->aim.moby->position);
                        if (firstDistance < lastDistance && *(float *)(other + 0x20) > 0.0f) {
                            *(int *)(other + 0x2A4) = 1; state->leads_attack = 0;
                            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
                            moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_WARNS);
                        }
                        break;
                    }
                } while ((s16)*list++ >= 0);
            }
        } else moby_turn_toward_target_and_step_pal((char *)object, state->aim.position, state->margin);
        break;
    case BARLOW_TRIBESMAN_TAUNTS:
        state->damage_taken = 0;
        angle = fast_arc_tan(state->aim.moby->position[0] - object->position[0], state->aim.moby->position[1] - object->position[1]);
        moby_step_controller_pal(object, object->position, angle);
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            distance = vec_distance_xy(object->position, state->aim.moby->position);
            if (distance < 12.0f) {
                state->damage_taken = 1;
                if (object->next_seq != 20) anim_start_blended_pal(object, 20, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_WATCHES, -1);
            } else {
                state->damage_taken = 1;
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_COMES_CLOSER, BARLOW_TRIBESMAN_WARNS);
            }
            if (state->leads_attack != 0) {
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_CHASES, BARLOW_TRIBESMAN_FIGHTS);
            }
        }
        break;
    case BARLOW_TRIBESMAN_WATCHES:
        moby_turn_toward_position(object, (float *)(void *)state->aim.moby, &state->brake, 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy(object->position, state->aim.moby->position) > 12.0f && math_random_int_below(10) == 1) {
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_COMES_CLOSER, -1);
        }
        if (vec_distance_xy(object->position, state->aim.moby->position) < 2.5f) {
            if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_HITS, -1);
        }
        if (math_random_int_below(3) == 1 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 25) anim_start_blended_pal(object, 25, 0, 8);
            if (math_random_int_below(3) == 1 && object->next_seq != 24) anim_start_blended_pal(object, 24, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_WARNS);
        }
        break;
    case BARLOW_TRIBESMAN_COMES_CLOSER:
        if (state->uses_route != 0) {
            if (enemy_walk_toward_target_l04_pal(object, state->aim.position, object->rot[2], 7.0f, 0.25f, state->margin)) {
                if (object->next_seq != 20) anim_start_blended_pal(object, 20, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_WATCHES, -1);
            }
        } else {
            moby_turn_toward_target_and_step_pal((char *)object, state->aim.position, state->margin);
        }
        if (vec_distance_xy(object->position, state->aim.moby->position) < 8.0f) {
            if (object->next_seq != 20) anim_start_blended_pal(object, 20, 0, 8);
            moby_set_state(object, BARLOW_TRIBESMAN_WATCHES, -1);
        }
        break;
    case BARLOW_TRIBESMAN_CHARGES:
        distance = vec_distance_xy(object->position, state->aim.moby->position);
        if (distance < 2.5f) {
            angle = fast_arc_tan(state->aim.position[0] - object->position[0], state->aim.position[1] - object->position[1]);
            if (FastDiffRots(object->rot[2], angle) < DEG(20)) {
                if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 5);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(object, BARLOW_TRIBESMAN_HITS, BARLOW_TRIBESMAN_FIGHTS);
                break;
            }
        }
        if (vec_distance_xy(object->position, state->aim.moby->position) < 2.5f) {
            angle = fast_arc_tan(state->aim.moby->position[0] - object->position[0], state->aim.moby->position[1] - object->position[1]);
            moby_step_controller_pal(object, object->position, angle);
            break;
        }
        if (vec_distance_xy(object->position, state->aim.moby->position) > 9.0f && math_random_int_below(4) == 1) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            goto return_to_follow;
        } else {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_turn_toward_target_and_step_pal((char *)object, state->aim.position, state->margin);
        }
        break;
    case BARLOW_TRIBESMAN_FOLLOWS_ESCAPE_PATH:
        state->move.arrive_distance = 1.5f;
        if (vec_distance_xy(object->position, state->aim.moby->position) < 2.5f) {
            if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 2);
            moby_set_state(object, BARLOW_TRIBESMAN_HITS, -1); state->escape_path = -1; state->move.braking = PAL_ACCEL(PER_SEC_SQ(3));
        } else {
            state->move.braking = 0.006f;
            if (path_follow_nodes_pal((char *)object, g_paths_l04[state->escape_path])) {
                if (state->leads_attack == 1) {
                    if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                    moby_set_state(object, BARLOW_TRIBESMAN_CHASES, BARLOW_TRIBESMAN_FIGHTS);
                } else {
                    state->damage_taken = 1;
                    if (math_random_int_below(3) == 1) {
                        if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
                        moby_set_state(object, BARLOW_TRIBESMAN_TAUNTS, BARLOW_TRIBESMAN_WARNS);
                    } else {
                        if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                        moby_set_state(object, BARLOW_TRIBESMAN_COMES_CLOSER, BARLOW_TRIBESMAN_WARNS);
                    }
                }
                state->escape_path = -1;
            }
        }
        break;
    case BARLOW_TRIBESMAN_HITS:
        state->damage_taken = 0;
        distance = moby_get_anim_value(object);
        if (object->seq == 14) {
            if (distance >= 10.0f && distance <= 15.0f) {
                moby_transform_joint_to_world(object, 2, &offset);
                target.f[0] = FastCos(object->rot[2]) * 0.5f;
                target.f[1] = FastSin(object->rot[2]) * 0.5f; target.f[2] = 0;
                FastVecAdd(&offset, &offset, &target);
                coll_sweep_from_object(object, &offset, 0x04000001, 0.4f, state->touch_damage, 1.0f, 0, 1, 0);
                target.f[0] = FastCos(object->rot[2]); target.f[1] = FastSin(object->rot[2]); target.f[2] = 0;
                FastVecAdd(&offset, &offset, &target);
                coll_sweep_from_object(object, &offset, 0x04000001, 0.4f, state->touch_damage, 1.0f, 0, 1, 0);
            }
            if (object->seq == 14 && distance < 10.0f) object->anim_speed = 0.65f;
            else object->anim_speed = 1.0f;
        } else object->anim_speed = 1.0f;
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (state->info.health > 1.0f) {
                if (object->next_seq != 31) anim_start_blended_pal(object, 31, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_RECOVERS, -1);
            } else {
                if (object->next_seq != 31) anim_start_blended_pal(object, 31, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_RECOVERS, -1);
            }
            if (object->behavior != BARLOW_TRIBESMAN_FIGHTS) {
                moby_set_state(object, BARLOW_TRIBESMAN_WATCHES, -1);
                if (object->next_seq != 20) anim_start_blended_pal(object, 20, 0, 8);
            }
        }
        break;
    case BARLOW_TRIBESMAN_RECOVERS:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(object->position, state->aim.moby->position) < 2.5f) {
            return_to_follow:
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_CHASES, -1);
            } else {
                if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
                moby_set_state(object, BARLOW_TRIBESMAN_CHASES, -1);
            }
        }
        break;
    }
    enemy_tick_timers_blend_pal(object);
    if (math_fabs(object->position[2] - oldHeight) < 0.005f) object->position[2] = oldHeight;
    return;
}
