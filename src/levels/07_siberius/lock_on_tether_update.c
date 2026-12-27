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

extern WeaponRow g_weapon_table_l07[];
extern int g_spherical_world_l07;
extern Vec4 g_zero_vector_l07 MACRO_ADDR;
extern int g_tether_beam_cooldown_l07;
extern short g_tether_slot_timers_l07[] MACRO_ADDR;
extern short g_tether_fade_table_l07[] MACRO_ADDR;
extern short g_tether_reset_times_l07[] MACRO_ADDR;
extern short g_tether_x_offsets_l07[] MACRO_ADDR;
extern CameraSystem g_camera_l07;
extern CollisionHit g_collision_hit_l07;
extern Moby *g_target_list_l07[];
extern float g_tether_start_points_l07[][4], g_tether_chain_steps_l07[][4];
extern Vec4 g_tether_chain_positions_l07[2][20];
extern VecQuad g_tether_default_point;
extern float g_tether_chain_heights_l07[];
extern Vec4 g_tether_chain_offsets_l07[];
extern float g_tether_chain_mirror_heights_l07[];
extern TetherBoltBefore g_tether_hit_headers_l07[];
extern TetherBolt g_tether_nodes_l07[];

extern float g_tether_reach_l07 __attribute__((sda));
extern float g_tether_side_angle_limit_l07 __attribute__((sda));
extern float g_tether_angle_limit_l07 __attribute__((sda));
extern float g_tether_wave_spacing_l07 __attribute__((sda));
extern float g_tether_amp_start_l07 __attribute__((sda));
extern float g_tether_amp_end_l07 __attribute__((sda));
extern float g_tether_height_phase_l07 __attribute__((sda));
extern float g_tether_wave_speed_l07 __attribute__((sda));
extern float g_tether_angle_phase_l07 __attribute__((sda));
extern float g_tether_twist_speed_l07 __attribute__((sda));
extern float g_tether_twist_spacing_l07 __attribute__((sda));
extern float g_tether_radial_amp_scale __attribute__((sda));
extern float g_tether_radial_scale_l07 __attribute__((sda));
extern float g_tether_wave_phase_l07 __attribute__((sda));
extern float g_tether_radial_speed __attribute__((sda));
extern float g_tether_radial_spacing __attribute__((sda));
extern float g_tether_jitter_min_l07 __attribute__((sda));
extern float g_tether_jitter_max_l07 __attribute__((sda));
extern float g_tether_aim_scale_l07 __attribute__((sda));
extern float g_tether_score_weight_l07 __attribute__((sda));
extern int g_beam_halo_color_l07 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Per-frame update of the lock-on tether: picks up to two targets, lays out the twenty-point
   chain with waves and collision, and spawns sparks. */
void lock_on_tether_update_l07(Moby *moby)
{
    int dual_lock = (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l07 * 0.05f;
    LockOnTetherVars *tether = moby->pvars;
    float first_target_pos[4] __attribute__((aligned(16)));
    float second_target_pos[4] __attribute__((aligned(16)));
    float scratch_vec[4] __attribute__((aligned(16)));
    HitInfo shot_query __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float step_vec[4] __attribute__((aligned(16)));
    float chain_dir[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Moby *passed_targets[128];
    float temp_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best_target = 0, *second_target = 0;
    int chain_blocked, passed_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_target_dist;
    float angle0, angle1;
    int passed_index;
    Moby *candidate;
    int target_index;
    float dist, ang, side_angle, forward_dot, side_len, score, up_dot, angle_score, distance_score;
    float dist_to_best;
    TargetInfo *first_target_info;
    TargetInfo *second_target_info;
    Moby *locked_first, *locked_second;
    float length, blend;
    float amp, height, angle, old_height, links_left;
    int mirror_idx;
    Moby *hit_target;
    TargetInfo *hit_info;
    float *up_part, first_up_dot;
    TargetInfo *first_hit_info;
    int first_hit_code;
    float second_up_dot;
    TargetInfo *second_hit_info;
    int second_hit_code;
    float arc_length, bend_angle, bend_sign;
    int j1, j2;
    float *jitter_offset;
    int spin;
    float spark_size, end_links_left;
    Vec4 *prev;
    float aim_up_dot, side_dist;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l07 = FastAddRotations(g_tether_height_phase_l07, g_tether_wave_speed_l07);
    g_tether_angle_phase_l07 = fast_subtract_rotations(g_tether_angle_phase_l07, g_tether_twist_speed_l07);
    g_tether_wave_phase_l07 = FastAddRotations(g_tether_wave_phase_l07, g_tether_radial_speed);

    if (tether->first_target == 0 || (dual_lock && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            target_index = 0;
            for (candidate = g_target_list_l07[0]; candidate != 0; candidate = g_target_list_l07[++target_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(first_target_pos, candidate->position, tether);
                                if (g_spherical_world_l07 != 0) {
                                    up_dot = FastVecDot(first_target_pos, g_hero.moby->rot_rows[2]);
                                    FastVecScale(second_target_pos, g_hero.moby->rot_rows[2], up_dot);
                                    FastVecSub(scratch_vec, first_target_pos, second_target_pos);
                                    dist = FastVecLength(scratch_vec);
                                } else {
                                    dist = vec_length_xy(first_target_pos);
                                }
                                if (!(g_tether_reach_l07 < dist)) {
                                    ang = FastDiffRots(g_camera_l07.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l07.pos[0], candidate->position[1] - g_camera_l07.pos[1]));
                                    if (!(g_tether_angle_limit_l07 < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l07 != 0) {
                                            FastVecSub(second_target_pos, candidate->position, g_hero.motion.pos);
                                            aim_up_dot = FastVecDot(second_target_pos, g_hero.moby->rot_rows[2]);
                                            FastVecScale(scratch_vec, g_hero.moby->rot_rows[2], aim_up_dot);
                                            FastVecSub(second_target_pos, second_target_pos, scratch_vec);
                                            forward_dot = FastVecDot(second_target_pos, g_hero.moby->rot_rows);
                                            side_len = FastVecLength(second_target_pos);
                                            if (side_len == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(forward_dot / side_len);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_side_angle_limit_l07 < side_angle)) {
                                                angle_score = (g_tether_angle_limit_l07 - ang) / g_tether_angle_limit_l07;
                                                distance_score = (g_tether_reach_l07 - dist) / g_tether_reach_l07;
                                                score = angle_score * g_tether_score_weight_l07 + distance_score;
                                                if (best_score < score) {
                                                    second_score = best_score;
                                                    best_score = score;
                                                    second_target = best_target;
                                                    best_target = candidate;
                                                } else if (second_score < score) {
                                                    second_target = candidate;
                                                    second_score = score;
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

    if (best_target != 0) {
        if (tether->first_target != 0) {
            second_target = best_target;
        } else {
            tether->first_target = best_target;
            tether->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l07) != 0)
                g_tether_beam_cooldown_l07 = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        dist_to_best = fast_vec_dist(tether, best_target->position);
        if (dist_to_best < g_tether_reach_l07 && dist_to_best + fast_vec_dist(best_target->position, second_target->position) < g_tether_reach_l07) {
            tether->u.s.second_frames = 0;
            tether->second_target = second_target;
        }
    }
    first_target_dist = 0.0f;
    if (tether->first_target != 0) {
        first_target_info = moby_get_target_info(tether->first_target);
        locked_first = tether->first_target;
        qcopy(first_target_pos, locked_first->position);
        FastVecScale(second_target_pos, locked_first->rot_rows[2], first_target_info->aim_height);
        FastVecAdd(first_target_pos, first_target_pos, second_target_pos);
        first_target_dist = fast_vec_dist(tether, first_target_pos);
        reach = first_target_dist * 0.05f;
    }
    if (tether->second_target != 0) {
        second_target_info = moby_get_target_info(tether->second_target);
        locked_second = tether->second_target;
        qcopy(second_target_pos, locked_second->position);
        FastVecScale(scratch_vec, locked_second->rot_rows[2], second_target_info->aim_height);
        FastVecAdd(second_target_pos, second_target_pos, scratch_vec);
        reach = (fast_vec_dist(first_target_pos, second_target_pos) + first_target_dist) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l07 = 0x207F20;
    else
        g_beam_halo_color_l07 = 0x7F2020;
    vec_clear_128(scratch_vec);
    make_hit_descriptor(&shot_query, moby, 0x210000, scratch_vec, (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    shot_query.kind = 5;
    shot_query.strength = 1;
    shot_query.source_class = (unsigned short)moby->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &shot_query);
    FastVecSub(aim_dir, tether->end, tether);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(link_offset, aim_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, link_offset, DEG(10));
    }
    chain_blocked = 0;
    FastVecScale(chain_dir, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l07[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l07[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l07 + (g_tether_amp_end_l07 - g_tether_amp_start_l07) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l07 + (float)i * g_tether_wave_spacing_l07));
        height += math_random_signed_float_range(g_tether_jitter_min_l07, g_tether_jitter_max_l07);
        old_height = g_tether_chain_heights_l07[i];
        g_tether_chain_heights_l07[i] = height;
        g_tether_chain_positions_l07[0][i].f[2] = g_tether_chain_positions_l07[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l07[0][i], &g_tether_chain_positions_l07[0][i]);
        FastVecSub(link_offset, &g_tether_chain_positions_l07[0][i], g_tether_chain_steps_l07[i]);
        lerp_vector(step_vec, link_offset, chain_dir, 0.85f);
        {
            float chain_len = FastVecLength(step_vec);
            if (chain_len == 0.0f) {
                prev = &g_tether_chain_positions_l07[0][i - 1];
                qcopy(&g_tether_chain_positions_l07[0][i], prev);
            } else {
                FastVecScale(step_vec, step_vec, reach / chain_len);
                FastVecAdd(&g_tether_chain_positions_l07[0][i], g_tether_chain_steps_l07[i], step_vec);
                qcopy(chain_dir, step_vec);
            }
        }
        g_tether_chain_positions_l07[0][i].f[2] = g_tether_chain_positions_l07[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_chain_positions_l07[0][i], g_tether_chain_steps_l07[i]);
        if (tether->first_target != 0) {
            if (!dual_lock || tether->second_target == 0) {
                FastVecSub(temp_vec, first_target_pos, &g_tether_chain_positions_l07[0][i]);
                length = FastVecLength(temp_vec);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        links_left = IntToFloat(0x13 - i);
                        reach = length / links_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(chain_dir, chain_dir, temp_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(temp_vec, second_target_pos, &g_tether_chain_positions_l07[0][i]);
                else
                    FastVecSub(temp_vec, first_target_pos, &g_tether_chain_positions_l07[0][i]);
                length = FastVecLength(temp_vec);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        links_left = IntToFloat(9 - i);
                        reach = length / links_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_links_left = IntToFloat(0x13 - i);
                        reach = length / end_links_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(chain_dir, chain_dir, temp_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l07 + (float)i * g_tether_twist_spacing_l07);
            amp = g_tether_radial_amp_scale * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l07 + (float)i * g_tether_radial_spacing));
            qcopy(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l07[i] = height;
            g_tether_chain_positions_l07[1][i].f[2] = g_tether_chain_positions_l07[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(link_offset[0], link_offset[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l07 * FastCos(angle);
                    side_shift[0] = FastCos(bearing) * radial;
                    side_shift[1] = FastSin(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l07[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[1][i], side_shift);
        } else {
            mirror_idx = 0x15 - i;
            qcopy(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[0][i]);
            g_tether_chain_positions_l07[1][i].f[2] = g_tether_chain_positions_l07[1][i].f[2] + g_tether_chain_mirror_heights_l07[mirror_idx];
            FastVecAdd(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[1][i], &g_tether_chain_offsets_l07[mirror_idx]);
            qcopy(side_shift, &g_tether_chain_offsets_l07[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch_vec, &g_tether_chain_positions_l07[0][i], g_camera_l07.pos);
            if (g_spherical_world_l07 != 0) {
                float ray_proj = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
                {
                    char *up_axis = g_hero.moby->rot_rows[2];
                    FastVecScale(temp_vec, up_axis, ray_proj);
                    FastVecSub(scratch_vec, scratch_vec, temp_vec);
                }
            } else {
                scratch_vec[2] = 0;
            }
            side_dist = FastVecLength(scratch_vec);
            if (side_dist == 0.0f)
                scratch_vec[2] = 1.0f;
            else
                FastVecScale(scratch_vec, scratch_vec, 1.0f / side_dist);
            scratch_vec[3] = HIT_PUSH_MARK;
            qcopy(&shot_query, scratch_vec);
            chain_blocked = CollLine(g_tether_start_points_l07[i], &g_tether_chain_positions_l07[0][i], 0x10, moby, 0);
            if (chain_blocked != 0) {
                hit_target = (Moby *)g_collision_hit_l07.moby;
                if (hit_target != 0) {
                    hit_info = moby_get_target_info(hit_target);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_target, &shot_query);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &shot_query);
                    } else {
                        chain_blocked = 0;
                        passed_targets[passed_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (chain_blocked != 0) {
                    qcopy(&g_tether_chain_positions_l07[0][i], g_collision_hit_l07.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l07.point.f);
                    if ((Moby *)g_collision_hit_l07.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (passed_index = 0; passed_index < passed_count; passed_index++)
        passed_targets[passed_index]->collision = passed_targets[passed_index]->pclass->collision;
    if (chain_blocked == 0)
        qcopy(tether->end, &g_tether_default_point);
    /* Sends each locked target one impact, only while its halfwords at +0x40 and +0x44 (second
       target: +0x42 and +0x46) are both zero. */
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_buf.q;
        FastVecSub(temp_vec, tether->first_target->position, g_camera_l07.pos);
        if (g_spherical_world_l07 != 0) {
            first_up_dot = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(up_part, g_hero.moby->rot_rows[2], first_up_dot);
            FastVecSub(temp_vec, temp_vec, up_part);
        } else {
            temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, moby, 0x210000, temp_vec, (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)moby->oclass;
        first_hit_code = 5;
        QueueMobyImpact(tether->first_target, &hit_buf.a.r);
        first_hit_info = moby_get_target_info(tether->first_target);
        if ((float *)first_hit_info != 0) {
            if (first_hit_info->max_health == 1)
                first_hit_code = 1;
        }
        {
            short result = first_hit_code;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp_vec, tether->second_target->position, g_camera_l07.pos);
        if (g_spherical_world_l07 != 0) {
            second_up_dot = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], second_up_dot);
            FastVecSub(temp_vec, temp_vec, hit_buf.q);
        } else {
            temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, moby, 0x210000, temp_vec, (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)moby->oclass;
        second_hit_code = 5;
        QueueMobyImpact(tether->second_target, &hit_buf.b.r);
        second_hit_info = moby_get_target_info(tether->second_target);
        if ((float *)second_hit_info != 0) {
            if (second_hit_info->max_health == 1)
                second_hit_code = 1;
        }
        {
            short result = second_hit_code;
            tether->u.s.unk_46 = result;
        }
    }
    /* Four jagged five-point arcs, two at the start of the chain and two at its end. Each is
       re-rolled when its countdown expires and only jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_buf.q, from);
            }
            arc_length = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->end);
            arc_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l07[k]) != 0) {
            g_tether_slot_timers_l07[k] = g_tether_reset_times_l07[k];
            g_tether_fade_table_l07[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(temp_vec, aim_dir, arc_length);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[2], angle0);
            qcopy(g_tether_nodes_l07[k].points, hit_buf.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_nodes_l07[k].points[1], hit_buf.q, temp_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_hit_headers_l07[k].points[j1 - 1], g_camera_l07.pos);
                bend_angle = math_random_float_range(DEG(10), DEG(55)) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(temp_vec, temp_vec, hit_buf.q + 4, bend_angle);
                FastVecAdd(g_tether_nodes_l07[k].points + j1, &g_tether_hit_headers_l07[k].points[j1 - 1], temp_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter_offset = jitter[j2];
                FastVecSub(jitter_offset, g_tether_nodes_l07[k].points + j2, &g_tether_hit_headers_l07[k].points[j2 - 1]);
                jitter_offset[0] = jitter_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[1] = jitter_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[2] = jitter_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_nodes_l07[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_nodes_l07[k].points + j2, &g_tether_hit_headers_l07[k].points[j2 - 1], jitter[j2]);
            {
                int x = g_tether_x_offsets_l07[k];
                int y = g_tether_slot_timers_l07[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                bend_angle = IntToFloat(x);
                bend_angle = bend_angle / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - bend_angle) * 32.0f);
                g_tether_fade_table_l07[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(temp_vec, aim_dir, g_tether_aim_scale_l07);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_beam_halo_color_l07 | 0x7F000000, 0, spin, temp_vec, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, temp_vec, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_beam_halo_color_l07 | 0x7F000000, 0, spin, &g_zero_vector_l07, 0.0f, 1);
    }
}
