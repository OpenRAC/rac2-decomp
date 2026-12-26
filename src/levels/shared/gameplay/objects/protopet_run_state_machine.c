#include "names.h"
/*
 * func_L18_003F5650 (levels 18, 19, 20), built on its own at -G16. Cases 12 and 13 share
 * the function-scope `grp`, as retail does: one pseudo, so both loops keep it in $a1.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/protopet.h"
#include "structs/vector.h"
#include "structs/hit_info.h"


extern s32 g_player_stats[] __attribute__((section(".sdata")));
extern u8 *g_tether_l18_hit_result[];
extern u8 *g_nearby_hit_targets[];
extern u32 g_frame_l18_counter[] __attribute__((section(".sdata")));
/* The 16-byte offset vector (0, 0, 0.5, 0); its size keeps it $gp-relative at -G16. */
extern float g_protopet_offset_vec[4] __attribute__((sda));
extern u16 *g_condition_target_lists[];
extern s32 g_max_l18_group_index[] __attribute__((section(".sdata")));
extern u8 *g_moby_l18_table[] __attribute__((section(".sdata")));
extern s32 *g_path_l18_table[];

extern int coll_test_point(void *, int, void *, float);
extern int coll_process_hit(void *, int, void *, int, float);
extern float moby_get_anim_value(void *);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float IntToFloat(int);
extern void func_002A05A8(void *);
extern void SetDeathBits(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
extern void vec_add_random_offset(void *, float);
extern int IsPointInCuboid(void *, int);
extern int ApplyObjectReaction(void *, void *, void *, int);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_measure_moby_against_entry(void *, int, float);
extern int path_advance(void *, void *, int, s16 *, int, float);
extern int moby_set_table_entry_byte(void *, int, int);
extern void protopet_start_turn_toward_target(void *, void *);
extern int protopet_is_action_finished(void *);
extern int protopet_is_near_pickup_ready(void *, void *);
extern int protopet_is_target_close_front(void *, void *);
extern int protopet_find_for_group(void *);
extern void protopet_end_action(void *, int);
extern u8 *protopet_count_group(void *, s32 *);
extern void protopet_launch_shot(void *, void *, void *);
extern int protopet_is_in_state_substate(void *);

/* Runs the Protopet state machine: idling, wandering, chasing, attacking, shooting and dying. */
void protopet_run_state_machine(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    float vec[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    s32 spawn_limit;
    ProtopetVars *vars;
    s32 group_id;

    vars = moby->pvars;
    switch (moby->state) {
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            vars->can_hop = 0;
            anim_start_blended(moby, 9, 0, 3);
            func_002A05A8(moby);
            moby->in_view = 1;
            moby->scale = 0.001f;
            moby->flags &= ~MOBY_HIDDEN;
            vars->bite_count = 0;
            vars->wait_frames = math_random_int_range(0xB4, 0xB4);
            vars->hops_left = math_random_int_range(2, 4);
        } else {
            if (vars->can_hop == 0 && moby->state_time >= 0x1F) {
                vars->can_hop = 1;
            }
            if (moby->scale < vars->full_scale) {
                moby->scale += vars->full_scale * 0.1f;
            }
            if (protopet_is_action_finished(moby) != 0) {
                moby->scale = vars->full_scale;
                moby_set_state(moby, 6, 2);
                moby_set_state(moby, 7, -1);
            }
        }
        *(VecQuad *)offset = 0;
        offset[2] = vars->move.clearance + vars->move.radius;
        *(VecQuad *)vec = *(VecQuad *)offset;
        FastVecAdd(point, moby->position, vec);
        coll_sweep_from_object(moby, point, 0x4000000, 0, 1, 0, vars->move.radius + 0.2f, 10.0f, 1.0f);
        break;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            vars->move.radius = 0.34f;
            vars->move.max_step_up = 0.1f;
            vars->move.clearance = 0.0f;
            if (moby->next_seq != 9) {
                anim_start_blended(moby, 9, 0, 0);
            }
            moby->in_view = 0;
            moby->command = 0;
            moby->flags |= MOBY_HIDDEN;
            break;
        }
        if (moby->command == 0) {
            if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) != 0) {
                moby->state_time = 0;
                moby->command = 1;
            }
            break;
        }
        if (moby->command != 1) {
            break;
        }
        *(VecQuad *)offset = 0;
        offset[2] = vars->move.clearance + vars->move.radius;
        *(VecQuad *)vec = *(VecQuad *)offset;
        FastVecAdd(point, moby->position, vec);
        coll_sweep_from_object(moby, point, 0x4000000, 0, 1, 0, vars->move.radius + vars->move.radius, 10.0f,
                      1.0f);
        if (moby->state_time >= 0xB) {
            vec_scale_to_length(offset, moby->rot_rows, 0.06666667f);
            offset[2] = 0.033333335f;
            protopet_launch_shot(moby, moby->position, offset);
        }
        break;
    case 7:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 0) {
                anim_start_blended(moby, 0, 0, 0xA);
            }
        } else if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 16: {
        float hero_distance;
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 2) {
                anim_start_blended(moby, 2, 0, 0xA);
            }
            vec_scale_to_length(vars->move.velocity, moby->rot_rows, -0.06666667f);
            break;
        }
        hero_distance = moby_get_anim_value(moby);
        if (moby->anim_speed == 1.0f && 23.0f < hero_distance) {
            moby->anim_speed = -0.65f;
            vec_scale_to_length(vars->move.velocity, moby->rot_rows, 0.13333334f);
            vars->move.velocity[2] += 0.1388889f;
        } else if (moby->anim_speed == -0.65f && hero_distance < 3.0f) {
            moby->anim_speed = 1.0f;
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    }
    case 6:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != math_random_int_below(2) + 1) {
                anim_start_blended(moby, math_random_int_below(2) + 1, 0, math_random_int_range(9, 0xF));
            }
            vars->call_delay = math_random_int_range(0x1E0, 0x258);
        } else if ((s32)vars->linked_pet != 0) {
            moby_set_state(moby, 0xB, -1);
        } else if (vars->route_278 != -1) {
            moby_set_state(moby, 0xD, -1);
        } else if (vars->sees_target == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_set_state(moby, 0xC, -1);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (math_random_int_below(0x31) == 0) {
                if (moby->next_seq != 0xA) {
                    anim_start_blended(moby, 0xA, 0, math_random_int_range(9, 0xF));
                }
                moby->anim_speed = math_random_float_range(0.85f, 1.15f);
            } else {
                if (moby->next_seq != math_random_int_below(2) + 1) {
                    anim_start_blended(moby, math_random_int_below(2) + 1, 0, math_random_int_range(9, 0xF));
                }
                moby->anim_speed = math_random_float_range(0.85f, 1.15f);
            }
        }
        break;
    case 8:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 0xA) {
                anim_start_blended(moby, 0xA, 0, 0xA);
            }
        } else if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 9:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 6) {
                anim_start_blended(moby, 6, 0, 0xA);
            }
            moby->command = 0;
            vars->spawn_count = 0;
            break;
        }
        if (moby->command == 0 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (moby->next_seq != 7) {
                anim_start_blended(moby, 7, 0, 0xA);
            }
            moby->command = 1;
        } else if (moby->command == 1) {
            spawn_limit = 0x32;
            if (moby->state_time >= 0x15) {
                u8 *spawn;
                moby->state_time = 0;
                spawn = protopet_count_group(vars->group, &spawn_limit);
                if (spawn != 0) {
                    float wobble;
                    FastVecAdd(point, moby->position, g_protopet_offset_vec);
                    vec_clear_128(vec);
                    vec[2] = 0.13333334f;
                    wobble = math_random_float_range(2.0f, 3.0f) * 0.016666668f;
                    vec[0] = vec[0] + (math_random_int_below(2) != 0 ? wobble : -wobble);
                    wobble = math_random_float_range(2.0f, 3.0f) * 0.016666668f;
                    vec[1] = vec[1] + (math_random_int_below(2) != 0 ? wobble : -wobble);
                    protopet_launch_shot(spawn, point, vec);
                    *(s32 *)(spawn + 0xB8) = (s32)moby->parent;
                    (vars->spawn_count)++;
                }
            }
            if (vars->spawn_count >= 3 || spawn_limit == 0) {
                if (moby->next_seq != 8) {
                    anim_start_blended(moby, 8, 0, 0xA);
                }
                moby->command = 2;
            }
        } else if (moby->command == 2) {
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(moby, moby->prev_state, -1);
            }
        }
        break;
    case 10: {
        float hero_distance;
        s32 count;
        s32 i;
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            break;
        }
        hero_distance = moby_get_anim_value(moby);
        if (moby->seq == 5 && hero_distance < 10.0f) {
            moby_set_controller_speed_limits(moby, 0.083333336f, 0.33333334f, 0.1939255f, 2.9088826f);
            if (moby->prev_state == 0xB && vars->linked_pet != 0) {
                protopet_start_turn_toward_target(moby, ((u8 *)vars->linked_pet) + 0x10);
            } else {
                protopet_start_turn_toward_target(moby, vars->aim.position);
            }
        }
        if (moby->seq == 5 && 10.0f < hero_distance && hero_distance < 17.0f) {
            moby_transform_joint_to_world(moby, 0, point);
            count = coll_process_hit(point, 0, moby, 0, 0.2f);
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    Moby *other = g_nearby_hit_targets[i];
                    Hero *hero = &g_hero;
                    if (other == hero->moby) {
                        qcopy(vec, hero->motion.pos);
                    } else {
                        qcopy(vec, other->position);
                        if (other->oclass == MOBY_CLASS_PROTOPET) {
                            continue;
                        }
                    }
                    FastVecSub(offset, other->position, moby->position);
                    offset[2] = 0.0f;
                    vec_scale_to_length(offset, offset, 2.0f);
                    offset[3] = HIT_PUSH_MARK;
                    moby_queue_hit(other, moby, 0x10001, other->position, offset, vars->info.damage);
                }
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0044444446f, 0.13333334f, 0.003490659f, 0.20943955f);
            if (g_hero.damage_source_moby == moby) {
                u8 next = moby->prev_state;
                moby_set_state(moby, 8, -1);
                moby->prev_state = next;
            } else {
                moby_set_state(moby, moby->prev_state, -1);
            }
        }
        break;
    }
    case 11: {
        Moby *other;
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 4) {
                anim_start_blended(moby, 4, 0, 0xA);
            }
            vars->turn_speed = 0.017453294f;
            break;
        }
        qcopy_nc(vars->point, ((u8 *)vars->linked_pet) + 0x10);
        if (protopet_is_in_state_substate(vars->linked_pet) != 0 && protopet_is_target_close_front(moby, ((u8 *)vars->linked_pet) + 0x10) != 0) {
            moby_set_state(moby, 0xA, -1);
            break;
        }
        if (protopet_is_near_pickup_ready(moby, vars->linked_pet) != 0) {
            moby_set_state(moby, 8, -1);
            break;
        }
        other = vars->linked_pet;
        if (other == 0 || other->state == MOBY_FREE || other->state == MOBY_DELETED || (other->flags & MOBY_HIDDEN)) {
            vars->linked_pet = 0;
            moby_set_state(moby, 0xC, -1);
            moby_set_state(moby, 8, -1);
        }
        break;
    }
    case 12: {
        u8 phase;
        if (flag_set_first_pending(moby) != 0) {
            float turn_degrees;
            if (moby->next_seq != 4) {
                anim_start_blended(moby, 4, 0, 0xA);
            }
            turn_degrees = math_random_float_range(15.0f, 30.0f);
            vars->turn_speed = turn_degrees * (math_random_int_below(2) != 0 ? -0.017453294f : 0.017453294f);
            moby->command = 0;
        }
        phase = moby->command;
        if (phase == 0) {
            qcopy(vars->point, vars->aim.position);
            group_id = vars->group_id;
            if (group_id != -1 && (g_frame_l18_counter[0] & 7) == (((s32)moby >> 8) & 7)) {
                u16 *group_entry;
                float best = 1000.0f;
                s32 lost = 1;
                for (group_entry = g_condition_target_lists[group_id];
                     (u8)group_id != 0xFF && group_id <= g_max_l18_group_index[0] && group_entry != 0
                     && ((group_entry != 0 && (s16)group_entry[-1] >= 0) || group_entry == g_condition_target_lists[group_id]);
                     group_id = vars->group_id, group_entry++) {
                    Moby *other = g_moby_l18_table[0] + ((*group_entry & 0x7FFF) << 8);
                    if (other == 0) {
                        break;
                    }
                    if (other->state != MOBY_FREE) {
                        if (other->state != MOBY_DELETED) {
                            float candidate_distance;
                            lost = 0;
                            candidate_distance = vec_distance_xy(moby->position, other->position);
                            if (candidate_distance < best) {
                                best = candidate_distance;
                            }
                        }
                    }
                }
                if (lost) {
                    vars->route_278 = -1;
                    vars->group_id = -1;
                }
            }
            if (protopet_is_target_close_front(moby, vars->aim.position) != 0) {
                moby->state_time = 0;
                moby->command = 1;
                if (moby->next_seq != math_random_int_below(2) + 1) {
                    anim_start_blended(moby, math_random_int_below(2) + 1, 0, 0xA);
                }
            }
        } else if (phase == 1) {
            if (protopet_is_target_close_front(moby, vars->aim.position) != 0 && vars->move.blocked_frames < 2) {
                moby_set_state(moby, 0xA, -1);
            } else if (moby->state_time >= 0x3D) {
                moby_set_state(moby, 0xC, -1);
            }
        }
        if (protopet_find_for_group(moby) != 0) {
            moby_set_state(moby, 9, 2);
        }
        if (vars->sees_target != 1) {
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    case 13: {
        u16 *group_entry;
        s32 lost;
        if (flag_set_first_pending(moby) != 0) {
            float turn_degrees;
            if (moby->next_seq != 4) {
                anim_start_blended(moby, 4, 0, 0xA);
            }
            vars->path_point = path_measure_moby_against_entry(moby->position, vars->route_278, 0.0f);
            turn_degrees = math_random_float_range(15.0f, 30.0f);
            vars->turn_speed = turn_degrees * (math_random_int_below(2) != 0 ? -0.017453294f : 0.017453294f);
            moby_set_controller_speed_limits(moby, 0.0016666667f, 0.050000004f, 0.003490659f, 0.10471977f);
            break;
        }
        path_advance(moby, vars->point, vars->route_278, (s16 *)&vars->path_point, 0, 3.0f);
        group_id = vars->group_id;
        if (group_id == -1) {
            break;
        }
        if ((g_frame_l18_counter[0] & 0x3F) != (((s32)moby >> 8) & 0x3F)) {
            break;
        }
        lost = 1;
        for (group_entry = g_condition_target_lists[group_id];
             (vars->group_id & 0xFF) != 0xFF && vars->group_id <= g_max_l18_group_index[0] && group_entry != 0
             && ((group_entry != 0 && (s16)group_entry[-1] >= 0) || group_entry == g_condition_target_lists[vars->group_id]);
             group_entry++) {
            Moby *other = g_moby_l18_table[0] + ((*group_entry & 0x7FFF) << 8);
            if (other == 0) {
                break;
            }
            if (other->state != MOBY_FREE) {
                if (other->state != MOBY_DELETED) {
                    lost = 0;
                    break;
                }
            }
        }
        if (lost) {
            vars->route_278 = -1;
            vars->group_id = -1;
            moby_set_state(moby, 0xC, -1);
        }
        break;
    }
    case 14:
        if (flag_set_first_pending(moby) != 0) {
            s32 next;
            s32 *path;
            vars->reaction.big_hit = 1.0f;
            vars->reaction.small_hit = 1.0f;
            vars->move.arrive_distance = 0.001f;
            vars->path_point = path_measure_moby_against_entry(moby->position, vars->route_26C, 0.0f);
            if (vars->reverse != 0) {
                if (vars->path_point == 0) {
                    next = *g_path_l18_table[vars->route_26C] - 1;
                } else {
                    next = vars->path_point - 1;
                }
            } else {
                next = (vars->path_point == *g_path_l18_table[vars->route_26C] - 1) ? 0
                                                                                           : vars->path_point + 1;
            }
            path = g_path_l18_table[vars->route_26C];
            FastVecSub(point, path + (next * 4 + 4), path + (vars->path_point * 4 + 4));
            FastVecSub(vec, g_path_l18_table[vars->route_26C] + (vars->path_point * 4 + 4), moby->position);
            if (FastVecDot(vec, point) < 0.0f) {
                vars->path_point = next;
            }
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            if (moby->next_seq != math_random_int_below(2) + 1) {
                anim_start_blended(moby, math_random_int_below(2) + 1, math_random_int_below(0xA), 0xA);
            }
            moby->command = 0;
            break;
        }
        if (moby->command == 0) {
            if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index) != 0) {
                moby->command = 1;
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_set_table_entry_byte(moby, 0, 2);
            }
        } else {
            float target_distance;
            u8 *pos;
            if (path_advance(moby, vars->point, vars->route_26C, (s16 *)&vars->path_point,
                                  vars->reverse, 0.2f) == 0) {
                moby_set_state(moby, 0xF, -1);
            }
            pos = moby->position;
            target_distance = fast_vec_dist(pos, g_hero.motion.pos);
            if (target_distance < 8.0f) {
                if (moby->next_seq != 1) {
                    anim_start_blended(moby, 1, 0, 0xA);
                }
                if (target_distance < 2.0f) {
                    u8 *hit;
                    float reach;
                    qcopy(point, pos);
                    point[2] = point[2] + (vars->move.clearance + vars->move.radius);
                    reach = vars->move.radius + 0.2f;
                    coll_sweep_from_object(moby, point, 1, 0, 1, 0, reach, IntToFloat(g_player_stats[0]) * 0.25f, 1.0f);
                    if (coll_test_point(point, 1, moby, vars->move.radius + 0.2f) != 0) {
                        hit = g_tether_l18_hit_result[0];
                        if (hit != 0 && *(s16 *)(hit + 0xAA) != MOBY_CLASS_PROTOPET) {
                            *(s32 *)&vars->info.health = 0;
                            vec_scale_to_length(vec, moby->rot_rows, -1.0f);
                            vec_add_random_offset(vec, 0.3f);
                            ApplyObjectReaction(moby, &vars->reaction.fade.timer, vec, 2);
                            moby_set_state(moby, 0x11, 3);
                        }
                    }
                }
            }
        }
        break;
    case 15:
        if (flag_set_first_pending(moby) != 0) {
            vec_add_random_offset(vars->move.velocity, 0.050000004f);
            vars->move.velocity[2] = 0.083333336f;
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0xA);
            }
        } else if (moby->state_time >= 0x12D) {
            SetDeathBits(moby, 0, 1);
            protopet_end_action(moby, 0);
        }
        break;
    case 17: {
        s32 flags;
        float hero_distance;
        if (flag_set_first_pending(moby) != 0) {
            if (moby->seq == 0xC || moby->next_seq == 0xC) {
                moby->flags &= ~MOBY_IS_TARGET;
            }
            if (moby->prev_state == 0xE) {
                FastVecScale(vars->reaction.velocity, vars->reaction.velocity, 3.0f);
            }
        }
        flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
        if (moby->prev_state == 0xE || moby->prev_state == 0xF) {
            hero_distance = moby_get_anim_value(moby);
            if (moby->seq == 0xB && 16.0f < hero_distance) {
                moby_set_state(moby, 0xF, -1);
            }
        }
        hero_distance = moby_get_anim_value(moby);
        if ((flags & 1) || (moby->seq == 0xC && 15.0f < hero_distance && math_random_int_below(0xF) == 0)) {
            SetDeathBits(moby, 0, 1);
            protopet_end_action(moby, 0);
            break;
        }
        if (flags & 2) {
            u8 mode;
            vars->linked_pet = 0;
            mode = moby->behavior;
            moby_set_state(moby, 0xC, 2);
            if (mode == 1) {
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    }
    case 18:
        if (flag_set_first_pending(moby) != 0) {
            moby->flags &= ~MOBY_IS_TARGET;
            if (moby->behavior == 2) {
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xA);
                }
            }
            moby->anim_speed = 1.0f;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) || moby->state_time >= 0x3D) {
            *(s32 *)&vars->info.health = 0;
            SetDeathBits(moby, 0, 1);
            protopet_end_action(moby, 0);
        }
        break;
    case 0:
    default:
        break;
    }
}
