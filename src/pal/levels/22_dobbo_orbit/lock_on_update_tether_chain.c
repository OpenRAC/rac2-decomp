#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_frames.h"
#include "structs/tether.h"
#include "pvars/lock_on_tether.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */

extern WeaponRow g_weapon_table_l22[];
extern int g_hero_flag_a;
extern float g_effect_position_params[] MACRO_ADDR;
extern int g_tether_timer_l22;
extern short g_tether_dot_timers[] MACRO_ADDR;
extern short g_tether_dot_fades[] MACRO_ADDR;
extern short g_tether_dot_timer_resets[] MACRO_ADDR;
extern short g_tether_dot_x_positions[] MACRO_ADDR;
extern float g_camera_l22[];
extern char g_camera_position_l22[];
extern CollisionHitPart g_collision_hit_l22;
extern Moby *g_nearby_moby_list_l22[];
extern float g_tether_ray_starts_l22[][4], g_tether_ray_offsets_l22[][4];
extern Vec4 g_tether_points_l22[2][20];
extern VecQuad g_tether_anchor_vec_l22;
extern float g_tether_heights_l22[];
extern Vec4 g_tether_point_offsets_l22[];
extern float g_tether_height_offsets_l22[];
extern TetherBoltBefore g_tether_segment_headers_l22[];
extern TetherBolt g_tether_nodes_l22[];

extern float g_lock_on_reach_distance __attribute__((sda));
extern float g_lock_on_max_angle_a __attribute__((sda));
extern float g_lock_on_max_angle_b __attribute__((sda));
extern float g_tether_wave_height_step __attribute__((sda));
extern float g_tether_wave_amp_start_l22 __attribute__((sda));
extern float g_tether_wave_amp_end_l22 __attribute__((sda));
extern float g_tether_wave_height_phase_l22 __attribute__((sda));
extern float g_tether_wave_height_speed_l22 __attribute__((sda));
extern float g_tether_spiral_phase_l22 __attribute__((sda));
extern float g_tether_spiral_speed_l22 __attribute__((sda));
extern float g_tether_spiral_step_l22 __attribute__((sda));
extern float g_tether_side_amp __attribute__((sda));
extern float g_tether_radial_scale_l22 __attribute__((sda));
extern float g_tether_side_phase __attribute__((sda));
extern float g_tether_side_speed __attribute__((sda));
extern float g_tether_side_step __attribute__((sda));
extern float g_tether_noise_min_l22 __attribute__((sda));
extern float g_tether_noise_max_l22 __attribute__((sda));
extern float g_tether_vector_scale_l22 __attribute__((sda));
extern float g_lock_on_angle_score_weight __attribute__((sda));
extern int g_tether_ground_effect_color_l22 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the lock-on tether each frame: picks up to two targets in front of the player, then lays out the chain of points, its glow spots and sparks. */
void lock_on_update_tether_chain_l22_pal(Moby *self)
{
    int locked = (&g_weapon_table_l22[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_lock_on_reach_distance * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float target_pos[4] __attribute__((aligned(16)));
    float lock_point_b[4] __attribute__((aligned(16)));
    float work_vec[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float beam_direction[4] __attribute__((aligned(16)));
    float from_root[4] __attribute__((aligned(16)));
    float link[4] __attribute__((aligned(16)));
    float link_direction[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    Moby *held[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float segment_points[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int got, nheld;
    float best_score = 0.0f, second_score = 0.0f;
    float len;
    float angle0, angle1;
    int restore_index;
    Moby *candidate;
    int candidate_index;
    float dist, ang, side_angle, side_dot, side_length, score, proj, angle_closeness, distance_closeness;
    float first_distance;
    TargetInfo *lock_info_a;
    TargetInfo *lock_info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, links_left;
    int mirror_index;
    Moby *struck;
    TargetInfo *hinfo;
    float *tv, apj;
    TargetInfo *ainfo;
    int rehit_delay_a;
    float bpj;
    TargetInfo *binfo;
    int rehit_delay_b;
    float ksize, kf, bend_sign;
    int joint, jitter_joint;
    float *q;
    int spin;
    float tsize, end_links_left;
    Vec4 *prev;
    float proj2, radial_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_wave_height_phase_l22 = FastAddRotations(g_tether_wave_height_phase_l22, g_tether_wave_height_speed_l22);
    g_tether_spiral_phase_l22 = fast_subtract_rotations(g_tether_spiral_phase_l22, g_tether_spiral_speed_l22);
    g_tether_side_phase = FastAddRotations(g_tether_side_phase, g_tether_side_speed);

    if (rope->first_target == 0 || (locked && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_nearby_moby_list_l22[0]; candidate != 0; candidate = g_nearby_moby_list_l22[++candidate_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(target_pos, candidate->position, rope);
                                if (g_hero_flag_a != 0) {
                                    proj = FastVecDot(target_pos, g_hero.moby->rot_rows[2]);
                                    FastVecScale(lock_point_b, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(work_vec, target_pos, lock_point_b);
                                    dist = FastVecLength(work_vec);
                                } else {
                                    dist = vec_length_xy(target_pos);
                                }
                                if (!(g_lock_on_reach_distance < dist)) {
                                    ang = FastDiffRots(g_camera_l22[0x158 / 4], fast_arc_tan(candidate->position[0] - g_camera_l22[0x140 / 4], candidate->position[1] - g_camera_l22[0x144 / 4]));
                                    if (!(g_lock_on_max_angle_b < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_hero_flag_a != 0) {
                                            FastVecSub(lock_point_b, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(lock_point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(work_vec, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(lock_point_b, lock_point_b, work_vec);
                                            side_dot = FastVecDot(lock_point_b, g_hero.moby->rot_rows);
                                            side_length = FastVecLength(lock_point_b);
                                            if (side_length == 0.0f)
                                                continue;
                                            side_angle = 1.5707964f - FastArcSin(side_dot / side_length);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_lock_on_max_angle_a < side_angle)) {
                                                angle_closeness = (g_lock_on_max_angle_b - ang) / g_lock_on_max_angle_b;
                                                distance_closeness = (g_lock_on_reach_distance - dist) / g_lock_on_reach_distance;
                                                score = angle_closeness * g_lock_on_angle_score_weight + distance_closeness;
                                                if (best_score < score) {
                                                    second_score = best_score;
                                                    best_score = score;
                                                    second = best;
                                                    best = candidate;
                                                } else if (second_score < score) {
                                                    second = candidate;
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

    if (best != 0) {
        if (rope->first_target != 0) {
            second = best;
        } else {
            rope->first_target = best;
            rope->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_timer_l22) != 0)
                g_tether_timer_l22 = 8;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(rope, best->position);
        if (first_distance < g_lock_on_reach_distance && first_distance + fast_vec_dist(best->position, second->position) < g_lock_on_reach_distance) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    len = 0.0f;
    if (rope->first_target != 0) {
        lock_info_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(target_pos, target_a->position);
        FastVecScale(lock_point_b, target_a->rot_rows[2], lock_info_a->aim_height);
        FastVecAdd(target_pos, target_pos, lock_point_b);
        len = fast_vec_dist(rope, target_pos);
        reach = len * 0.05f;
    }
    if (rope->second_target != 0) {
        lock_info_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(lock_point_b, target_b->position);
        FastVecScale(work_vec, target_b->rot_rows[2], lock_info_b->aim_height);
        FastVecAdd(lock_point_b, lock_point_b, work_vec);
        reach = (fast_vec_dist(target_pos, lock_point_b) + len) * 0.05f;
    }
    if (locked)
        g_tether_ground_effect_color_l22 = 0x207F20;
    else
        g_tether_ground_effect_color_l22 = 0x7F2020;
    vec_clear_128(work_vec);
    make_hit_descriptor(&hit1, self, 0x210000, work_vec, (&g_weapon_table_l22[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero.moby, &hit1, 0.3f);
    FastVecSub(beam_direction, rope->end, rope);
    vec_scale_to_length(beam_direction, beam_direction, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(from_root, beam_direction, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(beam_direction, beam_direction, from_root, 0.17453295f);
    }
    got = 0;
    FastVecScale(link_direction, beam_direction, reach);
    nheld = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_points_l22[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_points_l22[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_wave_amp_start_l22 + (g_tether_wave_amp_end_l22 - g_tether_wave_amp_start_l22) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_height_phase_l22 + (float)i * g_tether_wave_height_step));
        height += math_random_signed_float_range(g_tether_noise_min_l22, g_tether_noise_max_l22);
        old = g_tether_heights_l22[i];
        g_tether_heights_l22[i] = height;
        g_tether_points_l22[0][i].f[2] = g_tether_points_l22[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_points_l22[0][i], &g_tether_points_l22[0][i]);
        FastVecSub(from_root, &g_tether_points_l22[0][i], g_tether_ray_offsets_l22[i]);
        lerp_vector(link, from_root, link_direction, 0.85f);
        {
            float link_length = FastVecLength(link);
            if (link_length == 0.0f) {
                prev = &g_tether_points_l22[0][i - 1];
                qcopy(&g_tether_points_l22[0][i], prev);
            } else {
                FastVecScale(link, link, reach / link_length);
                FastVecAdd(&g_tether_points_l22[0][i], g_tether_ray_offsets_l22[i], link);
                qcopy(link_direction, link);
            }
        }
        g_tether_points_l22[0][i].f[2] = g_tether_points_l22[0][i].f[2] + height;
        FastVecSub(from_root, &g_tether_points_l22[0][i], g_tether_ray_offsets_l22[i]);
        if (rope->first_target != 0) {
            if (!locked || rope->second_target == 0) {
                FastVecSub(s2B0, target_pos, &g_tether_points_l22[0][i]);
                length = FastVecLength(s2B0);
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
                    FastVecScale(s2B0, s2B0, reach / length);
                    lerp_vector(link_direction, link_direction, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, lock_point_b, &g_tether_points_l22[0][i]);
                else
                    FastVecSub(s2B0, target_pos, &g_tether_points_l22[0][i]);
                length = FastVecLength(s2B0);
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
                    FastVecScale(s2B0, s2B0, reach / length);
                    lerp_vector(link_direction, link_direction, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_spiral_phase_l22 + (float)i * g_tether_spiral_step_l22);
            amp = g_tether_side_amp * FastSin(math_wrap_angle_to_pi(g_tether_side_phase + (float)i * g_tether_side_step));
            qcopy(&g_tether_points_l22[1][i], &g_tether_points_l22[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_height_offsets_l22[i] = height;
            g_tether_points_l22[1][i].f[2] = g_tether_points_l22[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(from_root[0], from_root[1]), 1.5707965f);
                {
                    float radial = g_tether_radial_scale_l22 * FastCos(angle);
                    offset[0] = FastCos(bearing) * radial;
                    offset[1] = FastSin(bearing) * radial;
                    offset[2] = 0.0f;
                    qcopy_nc(&g_tether_point_offsets_l22[i], offset);
                }
            }
            FastVecAdd(&g_tether_points_l22[1][i], &g_tether_points_l22[1][i], offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_points_l22[1][i], &g_tether_points_l22[0][i]);
            g_tether_points_l22[1][i].f[2] = g_tether_points_l22[1][i].f[2] + g_tether_height_offsets_l22[mirror_index];
            FastVecAdd(&g_tether_points_l22[1][i], &g_tether_points_l22[1][i], &g_tether_point_offsets_l22[mirror_index]);
            qcopy(offset, &g_tether_point_offsets_l22[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(work_vec, &g_tether_points_l22[0][i], g_camera_position_l22);
            if (g_hero_flag_a != 0) {
                float cpj = FastVecDot(work_vec, g_hero.moby->rot_rows[2]);
                {
                    char *aim_axis = g_hero.moby->rot_rows[2];
                    FastVecScale(s2B0, aim_axis, cpj);
                    FastVecSub(work_vec, work_vec, s2B0);
                }
            } else {
                work_vec[2] = 0;
            }
            radial_length = FastVecLength(work_vec);
            if (radial_length == 0.0f)
                work_vec[2] = 1.0f;
            else
                FastVecScale(work_vec, work_vec, 1.0f / radial_length);
            work_vec[3] = HIT_PUSH_MARK;
            qcopy(&hit1, work_vec);
            got = CollLine(g_tether_ray_starts_l22[i], &g_tether_points_l22[0][i], 0x10, self, 0);
            if (got != 0) {
                struck = g_collision_hit_l22.moby;
                if (struck != 0) {
                    hinfo = moby_get_target_info(struck);
                    if ((float *)hinfo == 0) {
                        QueueMobyImpact(struck, &hit1);
                    } else if (struck->pclass == 0 || struck->pclass->type != 5) {
                        QueueMobyImpact(struck, &hit1);
                    } else {
                        got = 0;
                        held[nheld++] = struck;
                        struck->collision = 0;
                    }
                }
                if (got != 0) {
                    qcopy(&g_tether_points_l22[0][i], g_collision_hit_l22.point);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l22.point);
                    if (g_collision_hit_l22.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (restore_index = 0; restore_index < nheld; restore_index++)
        held[restore_index]->collision = held[restore_index]->pclass->collision;
    if (got == 0)
        qcopy(rope->end, &g_tether_anchor_vec_l22);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, rope->first_target->position, g_camera_position_l22);
        if (g_hero_flag_a != 0) {
            apj = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, self, 0x210000, s2B0, (&g_weapon_table_l22[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)self->oclass;
        rehit_delay_a = 5;
        QueueMobyImpact(rope->first_target, &hb.a.r);
        ainfo = moby_get_target_info(rope->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                rehit_delay_a = 1;
        }
        {
            short result = PAL_FRAMES(rehit_delay_a);
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->second_target->position, g_camera_position_l22);
        if (g_hero_flag_a != 0) {
            bpj = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, self, 0x210000, s2B0, (&g_weapon_table_l22[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)self->oclass;
        rehit_delay_b = 5;
        QueueMobyImpact(rope->second_target, &hb.b.r);
        binfo = moby_get_target_info(rope->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                rehit_delay_b = 1;
        }
        {
            short result = PAL_FRAMES(rehit_delay_b);
            rope->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hb.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hb.q, rope->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_dot_timers[k]) != 0) {
            g_tether_dot_timers[k] = PAL_FRAMES(g_tether_dot_timer_resets[k]);
            g_tether_dot_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(s2B0, beam_direction, ksize);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
            qcopy(g_tether_nodes_l22[k].points, hb.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_nodes_l22[k].points[1], hb.q, s2B0);
            for (joint = 2; joint < 5; joint++) {
                FastVecSub(hb.q + 4, &g_tether_segment_headers_l22[k].points[joint - 1], g_camera_position_l22);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_nodes_l22[k].points + joint, &g_tether_segment_headers_l22[k].points[joint - 1], s2B0);
            }
        } else {
            for (jitter_joint = 1; jitter_joint < 5; jitter_joint++) {
                q = segment_points[jitter_joint];
                FastVecSub(q, g_tether_nodes_l22[k].points + jitter_joint, &g_tether_segment_headers_l22[k].points[jitter_joint - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_nodes_l22[k].points, hb.q);
            for (jitter_joint = 1; jitter_joint < 5; jitter_joint++)
                FastVecAdd(g_tether_nodes_l22[k].points + jitter_joint, &g_tether_segment_headers_l22[k].points[jitter_joint - 1], segment_points[jitter_joint]);
            {
                int x = g_tether_dot_x_positions[k];
                int y = g_tether_dot_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_dot_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(s2B0, beam_direction, g_tether_vector_scale_l22 * 1.2f);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xC, tsize * 0.3f, tsize, g_tether_ground_effect_color_l22 | 0x7F000000, 0, spin, s2B0, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, s2B0, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xA, tsize * 0.1f, tsize, g_tether_ground_effect_color_l22 | 0x7F000000, 0, spin, g_effect_position_params, 1, 0.0f);
    }
}
