#include "names.h"
/*
 * func_PAL_L18_003F96E8 (levels 18, 19, 20), the PAL copy of func_L18_003F5650, built on its
 * own at -G16: the same C, with its frame counts and per-frame rates rescaled for 50 Hz. Cases
 * 12 and 13 share the function-scope `group`, as retail does: one pseudo, so both loops keep it
 * in $a1.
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
extern void func_PAL_002A0F68(void *);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
extern void vec_add_random_offset(void *, float);
extern int IsPointInCuboid(void *, int);
extern int moby_start_hit_reaction_pal(void *, void *, void *, int);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_measure_moby_against_entry(void *, int, float);
extern int path_advance(void *, void *, int, s16 *, int, float);
extern int moby_set_table_entry_byte(void *, int, int);
extern void protopet_start_turn_toward_target(void *, void *);
extern int protopet_is_action_finished_pal(void *);
extern int protopet_is_near_pickup_ready(void *, void *);
extern int protopet_is_target_close_front(void *, void *);
extern int protopet_find_for_group_pal(void *);
extern void protopet_end_action(void *, int);
extern u8 *protopet_count_group(void *, s32 *);
extern void protopet_launch_shot(void *, void *, void *);
extern int protopet_is_in_state_substate(void *);

/* Runs one frame of the Protopet state machine: idling, turning, shooting, hit reactions and following paths (PAL: 50 Hz timings). */
void protopet_run_state_machine_pal(Moby *object)
{
    float p[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float r[4] __attribute__((aligned(16)));
    s32 spawn_left;
    ProtopetVars *state;
    s32 group;

    state = object->pvars;
    switch (object->state) {
    case 3:
        if (flag_set_first_pending(object) != 0) {
            state->can_hop = 0;
            anim_start_blended_pal(object, 9, 0, 3);
            func_PAL_002A0F68(object);
            object->in_view = 1;
            object->scale = 0.001f;
            object->flags &= ~MOBY_HIDDEN;
            state->bite_count = 0;
            state->wait_frames = math_random_int_range(0xB4, 0xB4);
            state->hops_left = math_random_int_range(2, 4);
        } else {
            if (state->can_hop == 0 && object->state_time >= 0x1A) {
                state->can_hop = 1;
            }
            if (object->scale < state->full_scale) {
                object->scale += state->full_scale * 0.1f;
            }
            if (protopet_is_action_finished_pal(object) != 0) {
                object->scale = state->full_scale;
                moby_set_state(object, 6, 2);
                moby_set_state(object, 7, -1);
            }
        }
        *(VecQuad *)r = 0;
        r[2] = state->move.clearance + state->move.radius;
        *(VecQuad *)q = *(VecQuad *)r;
        FastVecAdd(p, object->position, q);
        coll_sweep_from_object(object, p, 0x4000000, 0, 1, 0, state->move.radius + 0.2f, 10.0f, 1.0f);
        break;
    case 2:
        if (flag_set_first_pending(object) != 0) {
            state->move.radius = 0.34f;
            state->move.max_step_up = 0.1f;
            state->move.clearance = 0.0f;
            if (object->next_seq != 9) {
                anim_start_blended_pal(object, 9, 0, 0);
            }
            object->in_view = 0;
            object->command = 0;
            object->flags |= MOBY_HIDDEN;
            break;
        }
        if (object->command == 0) {
            if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0) {
                object->state_time = 0;
                object->command = 1;
            }
            break;
        }
        if (object->command != 1) {
            break;
        }
        *(VecQuad *)r = 0;
        r[2] = state->move.clearance + state->move.radius;
        *(VecQuad *)q = *(VecQuad *)r;
        FastVecAdd(p, object->position, q);
        coll_sweep_from_object(object, p, 0x4000000, 0, 1, 0, state->move.radius + state->move.radius, 10.0f,
                      1.0f);
        if (object->state_time >= 0x9) {
            vec_scale_to_length(r, object->rot_rows, 0.080000006f);
            r[2] = 0.040000003f;
            protopet_launch_shot(object, object->position, r);
        }
        break;
    case 7:
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != 0) {
                anim_start_blended_pal(object, 0, 0, 0x8);
            }
        } else if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(object, object->prev_state, -1);
        }
        break;
    case 16: {
        float f;
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != 2) {
                anim_start_blended_pal(object, 2, 0, 0x8);
            }
            vec_scale_to_length(state->move.velocity, object->rot_rows, -0.080000006f);
            break;
        }
        f = moby_get_anim_value(object);
        if (object->anim_speed == 1.0f && 23.0f < f) {
            object->anim_speed = -0.65f;
            vec_scale_to_length(state->move.velocity, object->rot_rows, 0.16000001f);
            state->move.velocity[2] += 0.2f;
        } else if (object->anim_speed == -0.65f && f < 3.0f) {
            object->anim_speed = 1.0f;
            moby_set_state(object, object->prev_state, -1);
        }
        break;
    }
    case 6:
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != math_random_int_below(2) + 1) {
                anim_start_blended_pal(object, math_random_int_below(2) + 1, 0, math_random_int_range(9, 0xF));
            }
            state->call_delay = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
        } else if ((s32)state->linked_pet != 0) {
            moby_set_state(object, 0xB, -1);
        } else if (state->route_278 != -1) {
            moby_set_state(object, 0xD, -1);
        } else if (state->sees_target == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            moby_set_state(object, 0xC, -1);
        }
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (math_random_int_below(0x31) == 0) {
                if (object->next_seq != 0xA) {
                    anim_start_blended_pal(object, 0xA, 0, math_random_int_range(9, 0xF));
                }
                object->anim_speed = math_random_float_range(0.85f, 1.15f);
            } else {
                if (object->next_seq != math_random_int_below(2) + 1) {
                    anim_start_blended_pal(object, math_random_int_below(2) + 1, 0, math_random_int_range(9, 0xF));
                }
                object->anim_speed = math_random_float_range(0.85f, 1.15f);
            }
        }
        break;
    case 8:
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != 0xA) {
                anim_start_blended_pal(object, 0xA, 0, 0x8);
            }
        } else if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(object, object->prev_state, -1);
        }
        break;
    case 9:
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != 6) {
                anim_start_blended_pal(object, 6, 0, 0x8);
            }
            object->command = 0;
            state->spawn_count = 0;
            break;
        }
        if (object->command == 0 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 7) {
                anim_start_blended_pal(object, 7, 0, 0x8);
            }
            object->command = 1;
        } else if (object->command == 1) {
            spawn_left = 0x32;
            if (object->state_time >= 0x12) {
                u8 *spawn;
                object->state_time = 0;
                spawn = protopet_count_group(state->group, &spawn_left);
                if (spawn != 0) {
                    float d;
                    FastVecAdd(p, object->position, g_protopet_offset_vec);
                    vec_clear_128(q);
                    q[2] = 0.16000001f;
                    d = math_random_float_range(2.0f, 3.0f) * 0.020000001f;
                    q[0] = q[0] + (math_random_int_below(2) != 0 ? d : -d);
                    d = math_random_float_range(2.0f, 3.0f) * 0.020000001f;
                    q[1] = q[1] + (math_random_int_below(2) != 0 ? d : -d);
                    protopet_launch_shot(spawn, p, q);
                    *(s32 *)(spawn + 0xB8) = (s32)object->parent;
                    (state->spawn_count)++;
                }
            }
            if (state->spawn_count >= 3 || spawn_left == 0) {
                if (object->next_seq != 8) {
                    anim_start_blended_pal(object, 8, 0, 0x8);
                }
                object->command = 2;
            }
        } else if (object->command == 2) {
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(object, object->prev_state, -1);
            }
        }
        break;
    case 10: {
        float f;
        s32 count;
        s32 i;
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != 5) {
                anim_start_blended_pal(object, 5, 0, 0x8);
            }
            break;
        }
        f = moby_get_anim_value(object);
        if (object->seq == 5 && f < 10.0f) {
            moby_set_controller_speed_limits(object, 0.120000005f, 0.40000004f, 0.27925274f, 3.4906592f);
            if (object->prev_state == 0xB && state->linked_pet != 0) {
                protopet_start_turn_toward_target(object, ((u8 *)state->linked_pet) + 0x10);
            } else {
                protopet_start_turn_toward_target(object, state->aim.position);
            }
        }
        if (object->seq == 5 && 10.0f < f && f < 17.0f) {
            moby_transform_joint_to_world(object, 0, p);
            count = coll_process_hit(p, 0, object, 0, 0.2f);
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    u8 *e = g_nearby_hit_targets[i];
                    Hero *h = &g_hero;
                    if (e == h->moby) {
                        qcopy(q, h->motion.pos);
                    } else {
                        qcopy(q, e + 0x10);
                        if (*(s16 *)(e + 0xAA) == MOBY_CLASS_PROTOPET) {
                            continue;
                        }
                    }
                    FastVecSub(r, e + 0x10, object->position);
                    r[2] = 0.0f;
                    vec_scale_to_length(r, r, 2.0f);
                    r[3] = HIT_PUSH_MARK;
                    moby_queue_hit(e, object, 0x10001, e + 0x10, r, state->info.damage);
                }
            }
        }
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f, 0.005026549f, 0.25132746f);
            if (g_hero.damage_source_moby == object) {
                u8 next = object->prev_state;
                moby_set_state(object, 8, -1);
                object->prev_state = next;
            } else {
                moby_set_state(object, object->prev_state, -1);
            }
        }
        break;
    }
    case 11: {
        u8 *e;
        if (flag_set_first_pending(object) != 0) {
            if (object->next_seq != 4) {
                anim_start_blended_pal(object, 4, 0, 0x8);
            }
            state->turn_speed = 0.017453294f;
            break;
        }
        qcopy_nc(state->point, ((u8 *)state->linked_pet) + 0x10);
        if (protopet_is_in_state_substate(state->linked_pet) != 0 && protopet_is_target_close_front(object, ((u8 *)state->linked_pet) + 0x10) != 0) {
            moby_set_state(object, 0xA, -1);
            break;
        }
        if (protopet_is_near_pickup_ready(object, state->linked_pet) != 0) {
            moby_set_state(object, 8, -1);
            break;
        }
        e = state->linked_pet;
        if (e == 0 || e[0x20] == 0xFE || e[0x20] == 0xFD || (*(u16 *)(e + 0x34) & 1)) {
            state->linked_pet = 0;
            moby_set_state(object, 0xC, -1);
            moby_set_state(object, 8, -1);
        }
        break;
    }
    case 12: {
        u8 phase;
        if (flag_set_first_pending(object) != 0) {
            float f;
            if (object->next_seq != 4) {
                anim_start_blended_pal(object, 4, 0, 0x8);
            }
            f = math_random_float_range(15.0f, 30.0f);
            state->turn_speed = f * (math_random_int_below(2) != 0 ? -0.017453294f : 0.017453294f);
            object->command = 0;
        }
        phase = object->command;
        if (phase == 0) {
            qcopy(state->point, state->aim.position);
            group = state->group_id;
            if (group != -1 && (g_frame_l18_counter[0] & 7) == (((s32)object >> 8) & 7)) {
                u16 *g;
                float best = 1000.0f;
                s32 lost = 1;
                for (g = g_condition_target_lists[group];
                     (u8)group != 0xFF && group <= g_max_l18_group_index[0] && g != 0
                     && ((g != 0 && (s16)g[-1] >= 0) || g == g_condition_target_lists[group]);
                     group = state->group_id, g++) {
                    u8 *e = g_moby_l18_table[0] + ((*g & 0x7FFF) << 8);
                    if (e == 0) {
                        break;
                    }
                    if (e[0x20] != 0xFE) {
                        if (e[0x20] != 0xFD) {
                            float d;
                            lost = 0;
                            d = vec_distance_xy(object->position, e + 0x10);
                            if (d < best) {
                                best = d;
                            }
                        }
                    }
                }
                if (lost) {
                    state->route_278 = -1;
                    state->group_id = -1;
                }
            }
            if (protopet_is_target_close_front(object, state->aim.position) != 0) {
                object->state_time = 0;
                object->command = 1;
                if (object->next_seq != math_random_int_below(2) + 1) {
                    anim_start_blended_pal(object, math_random_int_below(2) + 1, 0, 0x8);
                }
            }
        } else if (phase == 1) {
            if (protopet_is_target_close_front(object, state->aim.position) != 0 && state->move.blocked_frames < 2) {
                moby_set_state(object, 0xA, -1);
            } else if (object->state_time >= 0x33) {
                moby_set_state(object, 0xC, -1);
            }
        }
        if (protopet_find_for_group_pal(object) != 0) {
            moby_set_state(object, 9, 2);
        }
        if (state->sees_target != 1) {
            moby_set_state(object, 6, -1);
        }
        break;
    }
    case 13: {
        u16 *g;
        s32 lost;
        if (flag_set_first_pending(object) != 0) {
            float f;
            if (object->next_seq != 4) {
                anim_start_blended_pal(object, 4, 0, 0x8);
            }
            state->path_point = path_measure_moby_against_entry(object->position, state->route_278, 0.0f);
            f = math_random_float_range(15.0f, 30.0f);
            state->turn_speed = f * (math_random_int_below(2) != 0 ? -0.017453294f : 0.017453294f);
            moby_set_controller_speed_limits(object, 0.0024f, 0.060000002f, 0.005026549f, 0.12566373f);
            break;
        }
        path_advance(object, state->point, state->route_278, (s16 *)&state->path_point, 0, 3.0f);
        group = state->group_id;
        if (group == -1) {
            break;
        }
        if ((g_frame_l18_counter[0] & 0x3F) != (((s32)object >> 8) & 0x3F)) {
            break;
        }
        lost = 1;
        for (g = g_condition_target_lists[group];
             (state->group_id & 0xFF) != 0xFF && state->group_id <= g_max_l18_group_index[0] && g != 0
             && ((g != 0 && (s16)g[-1] >= 0) || g == g_condition_target_lists[state->group_id]);
             g++) {
            u8 *e = g_moby_l18_table[0] + ((*g & 0x7FFF) << 8);
            if (e == 0) {
                break;
            }
            if (e[0x20] != 0xFE) {
                if (e[0x20] != 0xFD) {
                    lost = 0;
                    break;
                }
            }
        }
        if (lost) {
            state->route_278 = -1;
            state->group_id = -1;
            moby_set_state(object, 0xC, -1);
        }
        break;
    }
    case 14:
        if (flag_set_first_pending(object) != 0) {
            s32 next;
            s32 *path;
            state->reaction.big_hit = 1.0f;
            state->reaction.small_hit = 1.0f;
            state->move.arrive_distance = 0.001f;
            state->path_point = path_measure_moby_against_entry(object->position, state->route_26C, 0.0f);
            if (state->reverse != 0) {
                if (state->path_point == 0) {
                    next = *g_path_l18_table[state->route_26C] - 1;
                } else {
                    next = state->path_point - 1;
                }
            } else {
                next = (state->path_point == *g_path_l18_table[state->route_26C] - 1) ? 0
                                                                                           : state->path_point + 1;
            }
            path = g_path_l18_table[state->route_26C];
            FastVecSub(p, path + (next * 4 + 4), path + (state->path_point * 4 + 4));
            FastVecSub(q, g_path_l18_table[state->route_26C] + (state->path_point * 4 + 4), object->position);
            if (FastVecDot(q, p) < 0.0f) {
                state->path_point = next;
            }
            object->collision = 0;
            object->flags = (object->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            if (object->next_seq != math_random_int_below(2) + 1) {
                anim_start_blended_pal(object, math_random_int_below(2) + 1, math_random_int_below(0xA), 0x8);
            }
            object->command = 0;
            break;
        }
        if (object->command == 0) {
            if (state->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0) {
                object->command = 1;
                object->flags = (object->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                object->collision = object->pclass->collision;
                moby_set_table_entry_byte(object, 0, 2);
            }
        } else {
            float d;
            u8 *pos;
            if (path_advance(object, state->point, state->route_26C, (s16 *)&state->path_point,
                                  state->reverse, 0.2f) == 0) {
                moby_set_state(object, 0xF, -1);
            }
            pos = object->position;
            d = fast_vec_dist(pos, g_hero.motion.pos);
            if (d < 8.0f) {
                if (object->next_seq != 1) {
                    anim_start_blended_pal(object, 1, 0, 0x8);
                }
                if (d < 2.0f) {
                    u8 *hit;
                    float reach;
                    qcopy(p, pos);
                    p[2] = p[2] + (state->move.clearance + state->move.radius);
                    reach = state->move.radius + 0.2f;
                    coll_sweep_from_object(object, p, 1, 0, 1, 0, reach, IntToFloat(g_player_stats[0]) * 0.25f, 1.0f);
                    if (coll_test_point(p, 1, object, state->move.radius + 0.2f) != 0) {
                        hit = g_tether_l18_hit_result[0];
                        if (hit != 0 && *(s16 *)(hit + 0xAA) != MOBY_CLASS_PROTOPET) {
                            *(s32 *)&state->info.health = 0;
                            vec_scale_to_length(q, object->rot_rows, -1.0f);
                            vec_add_random_offset(q, 0.3f);
                            moby_start_hit_reaction_pal(object, &state->reaction.fade.timer, q, 2);
                            moby_set_state(object, 0x11, 3);
                        }
                    }
                }
            }
        }
        break;
    case 15:
        if (flag_set_first_pending(object) != 0) {
            vec_add_random_offset(state->move.velocity, 0.060000002f);
            state->move.velocity[2] = 0.10000001f;
            if (object->next_seq != 0xD) {
                anim_start_blended_pal(object, 0xD, 0, 0x8);
            }
        } else if (object->state_time >= 0xFB) {
            SetDeathBits_pal(object, 0, 1);
            protopet_end_action(object, 0);
        }
        break;
    case 17: {
        s32 flags;
        float f;
        if (flag_set_first_pending(object) != 0) {
            if (object->seq == 0xC || object->next_seq == 0xC) {
                object->flags &= ~MOBY_IS_TARGET;
            }
            if (object->prev_state == 0xE) {
                FastVecScale(state->reaction.velocity, state->reaction.velocity, 3.0f);
            }
        }
        flags = moby_dispatch_action_by_kind(object, &state->reaction.fade.timer);
        if (object->prev_state == 0xE || object->prev_state == 0xF) {
            f = moby_get_anim_value(object);
            if (object->seq == 0xB && 16.0f < f) {
                moby_set_state(object, 0xF, -1);
            }
        }
        f = moby_get_anim_value(object);
        if ((flags & 1) || (object->seq == 0xC && 15.0f < f && math_random_int_below(0xF) == 0)) {
            SetDeathBits_pal(object, 0, 1);
            protopet_end_action(object, 0);
            break;
        }
        if (flags & 2) {
            u8 mode;
            state->linked_pet = 0;
            mode = object->behavior;
            moby_set_state(object, 0xC, 2);
            if (mode == 1) {
                moby_set_state(object, 7, -1);
            }
        }
        break;
    }
    case 18:
        if (flag_set_first_pending(object) != 0) {
            object->flags &= ~MOBY_IS_TARGET;
            if (object->behavior == 2) {
                if (object->next_seq != 3) {
                    anim_start_blended_pal(object, 3, 0, 0x8);
                }
            }
            object->anim_speed = 1.0f;
        }
        if ((object->anim_flags & MOBY_ANIM_ENDED) || object->state_time >= 0x33) {
            *(s32 *)&state->info.health = 0;
            SetDeathBits_pal(object, 0, 1);
            protopet_end_action(object, 0);
        }
        break;
    case 0:
    default:
        break;
    }
}
