#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/tether.h"
#include "pvars/lock_on_tether.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */


extern WeaponRow g_weapon_table_l12[];
extern int g_spherical_world_l12;
extern Vec4 g_zero_vector_l12 MACRO_ADDR;
extern int g_tether_beam_cooldown_l12;
extern short g_tether_slot_timers_l12[] MACRO_ADDR;
extern short g_tether_segment_fades_l12[] MACRO_ADDR;
extern short g_tether_reset_times_l12[] MACRO_ADDR;
extern short g_tether_x_offsets_l12[] MACRO_ADDR;
extern CameraSystem g_camera_l12;
extern CollisionHit g_collision_hit_l12;
extern Moby *g_target_list_l12[];
extern float g_tether_start_points_l12[][4], g_tether_chain_steps_l12[][4];
extern Vec4 g_tether_chain_positions_l12[2][20];
extern VecQuad g_tether_end_point_l12;
extern float g_tether_chain_heights_l12[];
extern Vec4 g_tether_chain_offsets_l12[];
extern float g_tether_chain_mirror_heights_l12[];
extern TetherBoltBefore g_tether_hit_headers_l12[];
extern TetherBolt g_tether_nodes_l12[];

extern float g_tether_reach_l12 __attribute__((sda));
extern float g_tether_max_side_angle __attribute__((sda));
extern float g_tether_max_angle_l12 __attribute__((sda));
extern float g_tether_wave_spacing_l12 __attribute__((sda));
extern float g_tether_amp_start_l12 __attribute__((sda));
extern float g_tether_amp_end_l12 __attribute__((sda));
extern float g_tether_height_phase_l12 __attribute__((sda));
extern float g_tether_wave_speed_l12 __attribute__((sda));
extern float g_tether_angle_phase_l12 __attribute__((sda));
extern float g_tether_swirl_speed_l12 __attribute__((sda));
extern float g_tether_swirl_spacing_l12 __attribute__((sda));
extern float g_tether_amp_scale_l12 __attribute__((sda));
extern float g_tether_radial_scale_l12 __attribute__((sda));
extern float g_tether_wave_phase_l12 __attribute__((sda));
extern float g_tether_amp_phase_speed_l12 __attribute__((sda));
extern float g_tether_amp_phase_spacing_l12 __attribute__((sda));
extern float g_tether_jitter_min_l12 __attribute__((sda));
extern float g_tether_jitter_max_l12 __attribute__((sda));
extern float g_tether_vec_scale_l12 __attribute__((sda));
extern float g_tether_score_weight_l12 __attribute__((sda));
extern int g_beam_halo_color_l12 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether each frame: picks the best one or two targets in range and lets the
   chain of twenty points hang, swing and snap toward them from the hero's hand. The chain stops
   where it hits something, locked targets are sent hit messages, and arcs and glows are animated
   at both ends. */
void lock_on_tether_update_todano(Moby *self)
{
    int can_lock_two = (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l12 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float target_point[4] __attribute__((aligned(16)));
    float second_point[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    HitInfo first_hit __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float vec_d[4] __attribute__((aligned(16)));
    float new_segment[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Moby *passed_targets[128];
    float work_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int blocked, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float total_length;
    float spread_angle_a, spread_angle_b;
    int n;
    Moby *candidate;
    int list_index;
    float dist, yaw_diff, side_angle, forward_dot, flat_dist, score, along_up, yaw_score, range_score;
    float first_dist;
    TargetInfo *info_a;
    TargetInfo *info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, points_left;
    int mirror_index;
    Moby *hit_moby;
    TargetInfo *hit_info;
    float *up_part, up_dot_a;
    TargetInfo *target_info_a;
    int delay_a;
    float up_dot_b;
    TargetInfo *target_info_b;
    int delay_b;
    float arc_reach, fraction, zigzag_sign;
    int j1, j2;
    float *offset;
    int spin;
    float glow_size, end_points_left;
    Vec4 *prev;
    float up_dot, flat_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l12 = FastAddRotations(g_tether_height_phase_l12, g_tether_wave_speed_l12);
    g_tether_angle_phase_l12 = fast_subtract_rotations(g_tether_angle_phase_l12, g_tether_swirl_speed_l12);
    g_tether_wave_phase_l12 = FastAddRotations(g_tether_wave_phase_l12, g_tether_amp_phase_speed_l12);

    if (rope->first_target == 0 || (can_lock_two && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            list_index = 0;
            for (candidate = g_target_list_l12[0]; candidate != 0; candidate = g_target_list_l12[++list_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(target_point, candidate->position, rope);
                                if (g_spherical_world_l12 != 0) {
                                    along_up = FastVecDot(target_point, g_hero.moby->rot_rows[2]);
                                    FastVecScale(second_point, g_hero.moby->rot_rows[2], along_up);
                                    FastVecSub(vec_b, target_point, second_point);
                                    dist = FastVecLength(vec_b);
                                } else {
                                    dist = vec_length_xy(target_point);
                                }
                                if (!(g_tether_reach_l12 < dist)) {
                                    yaw_diff = FastDiffRots(g_camera_l12.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l12.pos[0], candidate->position[1] - g_camera_l12.pos[1]));
                                    if (!(g_tether_max_angle_l12 < yaw_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_dist` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l12 != 0) {
                                            FastVecSub(second_point, candidate->position, g_hero.motion.pos);
                                            up_dot = FastVecDot(second_point, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vec_b, g_hero.moby->rot_rows[2], up_dot);
                                            FastVecSub(second_point, second_point, vec_b);
                                            forward_dot = FastVecDot(second_point, g_hero.moby->rot_rows);
                                            flat_dist = FastVecLength(second_point);
                                            if (flat_dist == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(forward_dot / flat_dist);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_max_side_angle < side_angle)) {
                                                yaw_score = (g_tether_max_angle_l12 - yaw_diff) / g_tether_max_angle_l12;
                                                range_score = (g_tether_reach_l12 - dist) / g_tether_reach_l12;
                                                score = yaw_score * g_tether_score_weight_l12 + range_score;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second = best;
                                                    best = candidate;
                                                } else if (secondScore < score) {
                                                    second = candidate;
                                                    secondScore = score;
                                                }
                                            }
                                    }
                                }
                            }
                        }
                        }
                    }
                }
            }
        }
    }

    if (best != 0) {
        if (rope->first_target != 0) {
            second = best;
        } else {
            rope->first_target = best;
            rope->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l12) != 0)
                g_tether_beam_cooldown_l12 = 0xA;
        }
    }
    if (second != 0 && can_lock_two) {
        first_dist = fast_vec_dist(rope, best->position);
        if (first_dist < g_tether_reach_l12 && first_dist + fast_vec_dist(best->position, second->position) < g_tether_reach_l12) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    total_length = 0.0f;
    if (rope->first_target != 0) {
        info_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(target_point, target_a->position);
        FastVecScale(second_point, target_a->rot_rows[2], info_a->aim_height);
        FastVecAdd(target_point, target_point, second_point);
        total_length = fast_vec_dist(rope, target_point);
        segment_length = total_length * 0.05f;
    }
    if (rope->second_target != 0) {
        info_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(second_point, target_b->position);
        FastVecScale(vec_b, target_b->rot_rows[2], info_b->aim_height);
        FastVecAdd(second_point, second_point, vec_b);
        segment_length = (fast_vec_dist(target_point, second_point) + total_length) * 0.05f;
    }
    if (can_lock_two)
        g_beam_halo_color_l12 = 0x207F20;
    else
        g_beam_halo_color_l12 = 0x7F2020;
    vec_clear_128(vec_b);
    make_hit_descriptor(&first_hit, self, 0x210000, vec_b, (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    first_hit.kind = 5;
    first_hit.strength = 1;
    first_hit.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0.3f, 0x10, g_hero.moby, &first_hit);
    FastVecSub(direction, rope->end, rope);
    vec_scale_to_length(direction, direction, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(vec_d, direction, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(direction, direction, vec_d, DEG(10));
    }
    /* Walk the chain from the hand: each point keeps part of its last motion, is pulled toward
       the target and is kept one segment length from the hand-side anchor. */
    blocked = 0;
    FastVecScale(segment, direction, segment_length);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l12[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l12[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l12 + (g_tether_amp_end_l12 - g_tether_amp_start_l12) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l12 + (float)i * g_tether_wave_spacing_l12));
        height += math_random_signed_float_range(g_tether_jitter_min_l12, g_tether_jitter_max_l12);
        old_height = g_tether_chain_heights_l12[i];
        g_tether_chain_heights_l12[i] = height;
        g_tether_chain_positions_l12[0][i].f[2] = g_tether_chain_positions_l12[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l12[0][i], &g_tether_chain_positions_l12[0][i]);
        FastVecSub(vec_d, &g_tether_chain_positions_l12[0][i], g_tether_chain_steps_l12[i]);
        lerp_vector(new_segment, vec_d, segment, 0.85f);
        {
            float new_length = FastVecLength(new_segment);
            if (new_length == 0.0f) {
                prev = &g_tether_chain_positions_l12[0][i - 1];
                qcopy(&g_tether_chain_positions_l12[0][i], prev);
            } else {
                FastVecScale(new_segment, new_segment, segment_length / new_length);
                FastVecAdd(&g_tether_chain_positions_l12[0][i], g_tether_chain_steps_l12[i], new_segment);
                qcopy(segment, new_segment);
            }
        }
        g_tether_chain_positions_l12[0][i].f[2] = g_tether_chain_positions_l12[0][i].f[2] + height;
        FastVecSub(vec_d, &g_tether_chain_positions_l12[0][i], g_tether_chain_steps_l12[i]);
        if (rope->first_target != 0) {
            if (!can_lock_two || rope->second_target == 0) {
                FastVecSub(work_vec, target_point, &g_tether_chain_positions_l12[0][i]);
                length = FastVecLength(work_vec);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        segment_length = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        points_left = IntToFloat(0x13 - i);
                        segment_length = length / points_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(work_vec, work_vec, segment_length / length);
                    lerp_vector(segment, segment, work_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(work_vec, second_point, &g_tether_chain_positions_l12[0][i]);
                else
                    FastVecSub(work_vec, target_point, &g_tether_chain_positions_l12[0][i]);
                length = FastVecLength(work_vec);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        segment_length = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        points_left = IntToFloat(9 - i);
                        segment_length = length / points_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_points_left = IntToFloat(0x13 - i);
                        segment_length = length / end_points_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(work_vec, work_vec, segment_length / length);
                    lerp_vector(segment, segment, work_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l12 + (float)i * g_tether_swirl_spacing_l12);
            amp = g_tether_amp_scale_l12 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l12 + (float)i * g_tether_amp_phase_spacing_l12));
            qcopy(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l12[i] = height;
            g_tether_chain_positions_l12[1][i].f[2] = g_tether_chain_positions_l12[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(vec_d[0], vec_d[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l12 * FastCos(angle);
                    swirl_offset[0] = FastCos(bearing) * radial;
                    swirl_offset[1] = FastSin(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l12[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[0][i]);
            g_tether_chain_positions_l12[1][i].f[2] = g_tether_chain_positions_l12[1][i].f[2] + g_tether_chain_mirror_heights_l12[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[1][i], &g_tether_chain_offsets_l12[mirror_index]);
            qcopy(swirl_offset, &g_tether_chain_offsets_l12[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vec_b, &g_tether_chain_positions_l12[0][i], g_camera_l12.pos);
            if (g_spherical_world_l12 != 0) {
                float point_up_dot = FastVecDot(vec_b, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(work_vec, ax, point_up_dot);
                    FastVecSub(vec_b, vec_b, work_vec);
                }
            } else {
                vec_b[2] = 0;
            }
            flat_length = FastVecLength(vec_b);
            if (flat_length == 0.0f)
                vec_b[2] = 1.0f;
            else
                FastVecScale(vec_b, vec_b, 1.0f / flat_length);
            vec_b[3] = HIT_PUSH_MARK;
            qcopy(&first_hit, vec_b);
            blocked = CollLine(g_tether_start_points_l12[i], &g_tether_chain_positions_l12[0][i], 0x10, self, 0);
            if (blocked != 0) {
                hit_moby = (Moby *)g_collision_hit_l12.moby;
                if (hit_moby != 0) {
                    hit_info = moby_get_target_info(hit_moby);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_moby, &first_hit);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &first_hit);
                    } else {
                        blocked = 0;
                        passed_targets[passed_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_chain_positions_l12[0][i], g_collision_hit_l12.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l12.point.f);
                    if ((Moby *)g_collision_hit_l12.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Targets the chain passed through had their collision pointer cleared during the trace; put
       it back. */
    for (n = 0; n < passed_count; n++)
        passed_targets[n]->collision = passed_targets[n]->pclass->collision;
    if (blocked == 0)
        qcopy(rope->end, &g_tether_end_point_l12);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_buf.q;
        FastVecSub(work_vec, rope->first_target->position, g_camera_l12.pos);
        if (g_spherical_world_l12 != 0) {
            up_dot_a = FastVecDot(work_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(up_part, g_hero.moby->rot_rows[2], up_dot_a);
            FastVecSub(work_vec, work_vec, up_part);
        } else {
            work_vec[2] = 0;
        }
        vec_scale_to_length(work_vec, work_vec, 1.0f);
        work_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, work_vec, (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        delay_a = 5;
        QueueMobyImpact(rope->first_target, &hit_buf.a.r);
        target_info_a = moby_get_target_info(rope->first_target);
        if ((float *)target_info_a != 0) {
            if (target_info_a->max_health == 1)
                delay_a = 1;
        }
        {
            short result = delay_a;
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(work_vec, rope->second_target->position, g_camera_l12.pos);
        if (g_spherical_world_l12 != 0) {
            up_dot_b = FastVecDot(work_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], up_dot_b);
            FastVecSub(work_vec, work_vec, hit_buf.q);
        } else {
            work_vec[2] = 0;
        }
        vec_scale_to_length(work_vec, work_vec, 1.0f);
        work_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, work_vec, (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        delay_b = 5;
        QueueMobyImpact(rope->second_target, &hit_buf.b.r);
        target_info_b = moby_get_target_info(rope->second_target);
        if ((float *)target_info_b != 0) {
            if (target_info_b->max_health == 1)
                delay_b = 1;
        }
        {
            short result = delay_b;
            rope->u.s.unk_46 = result;
        }
    }
    /* Four jagged arcs of five points, two at the hand and two at the far end, redrawn from
       scratch when their timer runs out and jittered otherwise. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hit_buf.q, from);
            }
            arc_reach = 0.4f;
        } else {
            qcopy(hit_buf.q, rope->end);
            arc_reach = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l12[k]) != 0) {
            g_tether_slot_timers_l12[k] = g_tether_reset_times_l12[k];
            g_tether_segment_fades_l12[k] = 0;
            spread_angle_a = math_random_signed_float_range(DEG(30), DEG(60));
            spread_angle_b = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(work_vec, direction, arc_reach);
            math_apply_axis_rotation_to_quat(work_vec, work_vec, g_hero.basis[1], spread_angle_b);
            math_apply_axis_rotation_to_quat(work_vec, work_vec, g_hero.basis[2], spread_angle_a);
            qcopy(g_tether_nodes_l12[k].points, hit_buf.q);
            zigzag_sign = 1.0f;
            FastVecAdd(&g_tether_nodes_l12[k].points[1], hit_buf.q, work_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_hit_headers_l12[k].points[j1 - 1], g_camera_l12.pos);
                fraction = math_random_float_range(DEG(10), DEG(55)) * zigzag_sign;
                zigzag_sign = -zigzag_sign;
                math_apply_axis_rotation_to_quat(work_vec, work_vec, hit_buf.q + 4, fraction);
                FastVecAdd(g_tether_nodes_l12[k].points + j1, &g_tether_hit_headers_l12[k].points[j1 - 1], work_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                offset = tmp[j2];
                FastVecSub(offset, g_tether_nodes_l12[k].points + j2, &g_tether_hit_headers_l12[k].points[j2 - 1]);
                offset[0] = offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                offset[1] = offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                offset[2] = offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_nodes_l12[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_nodes_l12[k].points + j2, &g_tether_hit_headers_l12[k].points[j2 - 1], tmp[j2]);
            {
                int elapsed = g_tether_x_offsets_l12[k];
                int timer = g_tether_slot_timers_l12[k];
                if (elapsed < timer)
                    elapsed = timer - elapsed;
                else
                    elapsed = elapsed - timer;
                fraction = IntToFloat(elapsed);
                fraction = fraction / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - fraction) * 32.0f);
                g_tether_segment_fades_l12[k] = fade;
            }
        }
    }
    {
        spread_angle_a = math_random_signed_float_range(DEG(30), DEG(60));
        spread_angle_b = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(work_vec, direction, g_tether_vec_scale_l12);
        math_apply_axis_rotation_to_quat(work_vec, work_vec, g_hero.basis[1], spread_angle_b);
        math_apply_axis_rotation_to_quat(work_vec, work_vec, g_hero.basis[2], spread_angle_a);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.3f, glow_size, g_beam_halo_color_l12 | 0x7F000000, 0, spin, work_vec, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, work_vec, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, glow_size * 0.1f, glow_size, g_beam_halo_color_l12 | 0x7F000000, 0, spin, &g_zero_vector_l12, 0.0f, 1);
    }
}
