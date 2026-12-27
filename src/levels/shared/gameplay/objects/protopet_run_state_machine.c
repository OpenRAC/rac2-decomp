#include "common.h"
#include "structs/path.h"
#include "globals/player_stats.h"
#include "structs/collision.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/math.h"
/*
 * protopet_run_state_machine (levels 18, 19, 20), built on its own at -G16. Cases 12 and 13 share
 * the function-scope `grp`, as retail does: one pseudo, so both loops keep it in $a1.
 */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/protopet.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

extern PlayerStats g_player_stats __attribute__((section(".sdata")));
extern CollisionHit g_collision_hit_l18;
extern u8 *g_nearby_mobys_l18[];
extern u32 g_level_frame_count_l18[] __attribute__((section(".sdata")));
/* The 16-byte offset vector (0, 0, 0.5, 0); its size keeps it $gp-relative at -G16. */
extern float g_protopet_offset_vec[4] __attribute__((sda));
extern u16 *g_moby_group_lists_l18[];
extern s32 g_moby_group_count_l18[] __attribute__((section(".sdata")));
extern Moby *g_moby_pool_start_l18[] __attribute__((section(".sdata")));
extern LevelPath *g_paths_l18[];

extern int coll_process_hit(void *, float, int, void *, int);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void protopet_start_turn_toward_target(void *, void *);
extern int protopet_is_near_pickup_ready(void *, void *);
extern int protopet_find_for_group(void *);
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
    case PROTOPET_IS_LAUNCHED:
        if (flag_set_first_pending(moby) != 0) {
            vars->can_hop = 0;
            anim_start_blended(moby, 9, 0, 3);
            MobyAnimAdvance(moby);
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
                moby_set_state(moby, PROTOPET_STANDS, 2);
                moby_set_state(moby, PROTOPET_LANDS, -1);
            }
        }
        *(VecQuad *)offset = 0;
        offset[2] = vars->move.clearance + vars->move.radius;
        vec_copy(vec, offset);
        FastVecAdd(point, moby->position, vec);
        coll_sweep_from_object(moby, point, vars->move.radius + 0.2f, 0x4000000, 10.0f, 1.0f, 0, 1, 0);
        break;
    case PROTOPET_WAITS_FOR_LAUNCH:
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
            if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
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
        vec_copy(vec, offset);
        FastVecAdd(point, moby->position, vec);
        coll_sweep_from_object(moby, point, vars->move.radius + vars->move.radius, 0x4000000, 10.0f, 1.0f, 0, 1, 0);
        if (moby->state_time >= 0xB) {
            vec_scale_to_length(offset, moby->rot_rows, PER_SEC(4));
            offset[2] = PER_SEC(2);
            protopet_launch_shot(moby, moby->position, offset);
        }
        break;
    case PROTOPET_LANDS:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 0) {
                anim_start_blended(moby, 0, 0, 0xA);
            }
        } else if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case PROTOPET_TURNS: {
        float hero_distance;
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 2) {
                anim_start_blended(moby, 2, 0, 0xA);
            }
            vec_scale_to_length(vars->move.velocity, moby->rot_rows, -PER_SEC(4));
            break;
        }
        hero_distance = moby_get_anim_value(moby);
        if (moby->anim_speed == 1.0f && 23.0f < hero_distance) {
            moby->anim_speed = -0.65f;
            vec_scale_to_length(vars->move.velocity, moby->rot_rows, PER_SEC(8));
            vars->move.velocity[2] += PER_SEC_SQ(500);
        } else if (moby->anim_speed == -0.65f && hero_distance < 3.0f) {
            moby->anim_speed = 1.0f;
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    }
    case PROTOPET_STANDS:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != math_random_int_below(2) + 1) {
                anim_start_blended(moby, math_random_int_below(2) + 1, 0, math_random_int_range(9, 0xF));
            }
            vars->call_delay = math_random_int_range(0x1E0, 0x258);
        } else if (vars->linked_pet != 0) {
            moby_set_state(moby, PROTOPET_CHASES_PET, -1);
        } else if (vars->route_278 != -1) {
            moby_set_state(moby, PROTOPET_FOLLOWS_ROUTE, -1);
        } else if (vars->sees_target == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_set_state(moby, PROTOPET_CHASES, -1);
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
    case PROTOPET_GESTURES:
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 0xA) {
                anim_start_blended(moby, 0xA, 0, 0xA);
            }
        } else if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case PROTOPET_MULTIPLIES:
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
                    vec[2] = PER_SEC(8);
                    wobble = math_random_float_range(2.0f, 3.0f) * PER_SEC(1);
                    vec[0] = vec[0] + (math_random_int_below(2) != 0 ? wobble : -wobble);
                    wobble = math_random_float_range(2.0f, 3.0f) * PER_SEC(1);
                    vec[1] = vec[1] + (math_random_int_below(2) != 0 ? wobble : -wobble);
                    protopet_launch_shot(spawn, point, vec);
                    *(s32 *)(spawn + 0xB8) = moby->parent;
                    vars->spawn_count++;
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
    case PROTOPET_BITES: {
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
            moby_set_controller_speed_limits(moby, PER_SEC(5), PER_SEC(20), 0.1939255f, PER_SEC(DEG(10000)));
            if (moby->prev_state == 0xB && vars->linked_pet != 0) {
                protopet_start_turn_toward_target(moby, vars->linked_pet->position);
            } else {
                protopet_start_turn_toward_target(moby, vars->aim.position);
            }
        }
        if (moby->seq == 5 && 10.0f < hero_distance && hero_distance < 17.0f) {
            moby_transform_joint_to_world(moby, 0, point);
            count = coll_process_hit(point, 0.2f, 0, moby, 0);
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    Moby *other = g_nearby_mobys_l18[i];
                    if (other == g_hero.moby) {
                        qcopy(vec, g_hero.motion.pos);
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
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(16), PER_SEC(8), DEG(0.2f), PER_SEC(DEG(720)));
            if (g_hero.damage_source_moby == moby) {
                u8 next = moby->prev_state;
                moby_set_state(moby, PROTOPET_GESTURES, -1);
                moby->prev_state = next;
            } else {
                moby_set_state(moby, moby->prev_state, -1);
            }
        }
        break;
    }
    case PROTOPET_CHASES_PET: {
        Moby *other;
        if (flag_set_first_pending(moby) != 0) {
            if (moby->next_seq != 4) {
                anim_start_blended(moby, 4, 0, 0xA);
            }
            vars->turn_speed = DEG(1);
            break;
        }
        qcopy_nc(vars->point, vars->linked_pet->position);
        if (protopet_is_in_state_substate(vars->linked_pet) != 0 && protopet_is_target_close_front(moby, vars->linked_pet->position) != 0) {
            moby_set_state(moby, PROTOPET_BITES, -1);
            break;
        }
        if (protopet_is_near_pickup_ready(moby, vars->linked_pet) != 0) {
            moby_set_state(moby, PROTOPET_GESTURES, -1);
            break;
        }
        other = vars->linked_pet;
        if (other == 0 || other->state == MOBY_FREE || other->state == MOBY_DELETED || (other->flags & MOBY_HIDDEN)) {
            vars->linked_pet = 0;
            moby_set_state(moby, PROTOPET_CHASES, -1);
            moby_set_state(moby, PROTOPET_GESTURES, -1);
        }
        break;
    }
    case PROTOPET_CHASES: {
        u8 phase;
        if (flag_set_first_pending(moby) != 0) {
            float turn_degrees;
            if (moby->next_seq != 4) {
                anim_start_blended(moby, 4, 0, 0xA);
            }
            turn_degrees = math_random_float_range(15.0f, 30.0f);
            vars->turn_speed = turn_degrees * (math_random_int_below(2) != 0 ? -DEG(1) : DEG(1));
            moby->command = 0;
        }
        phase = moby->command;
        if (phase == 0) {
            qcopy(vars->point, vars->aim.position);
            group_id = vars->group_id;
            if (group_id != -1 && (g_level_frame_count_l18[0] & 7) == (((s32)moby >> 8) & 7)) {
                u16 *group_entry;
                float best = 1000.0f;
                s32 lost = 1;
                for (group_entry = g_moby_group_lists_l18[group_id];
                     (u8)group_id != 0xFF && group_id <= g_moby_group_count_l18[0] && group_entry != 0
                     && ((group_entry != 0 && (s16)group_entry[-1] >= 0) || group_entry == g_moby_group_lists_l18[group_id]);
                     group_id = vars->group_id, group_entry++) {
                    Moby *other = &g_moby_pool_start_l18[0][*group_entry & 0x7FFF];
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
                moby_set_state(moby, PROTOPET_BITES, -1);
            } else if (moby->state_time >= 0x3D) {
                moby_set_state(moby, PROTOPET_CHASES, -1);
            }
        }
        if (protopet_find_for_group(moby) != 0) {
            moby_set_state(moby, PROTOPET_MULTIPLIES, 2);
        }
        if (vars->sees_target != 1) {
            moby_set_state(moby, PROTOPET_STANDS, -1);
        }
        break;
    }
    case PROTOPET_FOLLOWS_ROUTE: {
        u16 *group_entry;
        s32 lost;
        if (flag_set_first_pending(moby) != 0) {
            float turn_degrees;
            if (moby->next_seq != 4) {
                anim_start_blended(moby, 4, 0, 0xA);
            }
            vars->path_point = path_measure_moby_against_entry(moby->position, vars->route_278, 0.0f);
            turn_degrees = math_random_float_range(15.0f, 30.0f);
            vars->turn_speed = turn_degrees * (math_random_int_below(2) != 0 ? -DEG(1) : DEG(1));
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(6), PER_SEC(3), DEG(0.2f), PER_SEC(DEG(360)));
            break;
        }
        path_advance(moby, vars->point, vars->route_278, &vars->path_point, 0, 3.0f);
        group_id = vars->group_id;
        if (group_id == -1) {
            break;
        }
        if ((g_level_frame_count_l18[0] & 0x3F) != (((s32)moby >> 8) & 0x3F)) {
            break;
        }
        lost = 1;
        for (group_entry = g_moby_group_lists_l18[group_id];
             (vars->group_id & 0xFF) != 0xFF && vars->group_id <= g_moby_group_count_l18[0] && group_entry != 0
             && ((group_entry != 0 && (s16)group_entry[-1] >= 0) || group_entry == g_moby_group_lists_l18[vars->group_id]);
             group_entry++) {
            Moby *other = &g_moby_pool_start_l18[0][*group_entry & 0x7FFF];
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
            moby_set_state(moby, PROTOPET_CHASES, -1);
        }
        break;
    }
    case PROTOPET_FOLLOWS_PATH:
        if (flag_set_first_pending(moby) != 0) {
            s32 next;
            LevelPath *path;
            vars->reaction.big_hit = 1.0f;
            vars->reaction.small_hit = 1.0f;
            vars->move.arrive_distance = 0.001f;
            vars->path_point = path_measure_moby_against_entry(moby->position, vars->route_26C, 0.0f);
            if (vars->reverse != 0) {
                if (vars->path_point == 0) {
                    next = g_paths_l18[vars->route_26C]->count - 1;
                } else {
                    next = vars->path_point - 1;
                }
            } else {
                next = (vars->path_point == g_paths_l18[vars->route_26C]->count - 1) ? 0
                                                                                           : vars->path_point + 1;
            }
            path = g_paths_l18[vars->route_26C];
            FastVecSub(point, &path->points[next], &path->points[vars->path_point]);
            FastVecSub(vec, &g_paths_l18[vars->route_26C]->points[vars->path_point].x, moby->position);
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
            if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
                moby->command = 1;
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_set_table_entry_byte(moby, 0, 2);
            }
        } else {
            float target_distance;
            u8 *pos;
            if (path_advance(moby, vars->point, vars->route_26C, &vars->path_point,
                                  vars->reverse, 0.2f) == 0) {
                moby_set_state(moby, PROTOPET_IS_THROWN, -1);
            }
            pos = moby->position;
            target_distance = fast_vec_dist(pos, g_hero.motion.pos);
            if (target_distance < 8.0f) {
                if (moby->next_seq != 1) {
                    anim_start_blended(moby, 1, 0, 0xA);
                }
                if (target_distance < 2.0f) {
                    Moby *hit;
                    float reach;
                    qcopy(point, pos);
                    point[2] = point[2] + (vars->move.clearance + vars->move.radius);
                    reach = vars->move.radius + 0.2f;
                    coll_sweep_from_object(moby, point, reach, 1, IntToFloat(*(s32 *)g_player_stats.unk_000) * 0.25f, 1.0f, 0, 1, 0);
                    if (coll_test_point(point, 1, moby, vars->move.radius + 0.2f) != 0) {
                        hit = g_collision_hit_l18.moby;
                        if (hit != 0 && hit->oclass != MOBY_CLASS_PROTOPET) {
                            vars->info.health = 0;
                            vec_scale_to_length(vec, moby->rot_rows, -1.0f);
                            vec_add_random_offset(vec, 0.3f);
                            ApplyObjectReaction(moby, &vars->reaction.fade.timer, vec, 2);
                            moby_set_state(moby, PROTOPET_IS_HIT, 3);
                        }
                    }
                }
            }
        }
        break;
    case PROTOPET_IS_THROWN:
        if (flag_set_first_pending(moby) != 0) {
            vec_add_random_offset(vars->move.velocity, PER_SEC(3));
            vars->move.velocity[2] = PER_SEC(5);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0xA);
            }
        } else if (moby->state_time >= 0x12D) {
            SetDeathBits(moby, 0, 1);
            protopet_end_action(moby, 0);
        }
        break;
    case PROTOPET_IS_HIT: {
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
                moby_set_state(moby, PROTOPET_IS_THROWN, -1);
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
            moby_set_state(moby, PROTOPET_CHASES, 2);
            if (mode == 1) {
                moby_set_state(moby, PROTOPET_LANDS, -1);
            }
        }
        break;
    }
    case PROTOPET_IS_CAUGHT:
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
            vars->info.health = 0;
            SetDeathBits(moby, 0, 1);
            protopet_end_action(moby, 0);
        }
        break;
    case 0:
    default:
        break;
    }
}
