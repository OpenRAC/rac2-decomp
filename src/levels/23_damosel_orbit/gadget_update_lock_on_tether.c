#include "common.h"
#include "structs/moby_blocks.h"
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


extern WeaponRow g_weapon_table_l23[];
extern int g_spherical_world_l23;
extern float g_zero_vec_l23[] MACRO_ADDR;
extern int g_tether_lock_timer_l23;
extern short g_tether_timers_l23[] MACRO_ADDR;
extern short g_tether_fades_l23[] MACRO_ADDR;
extern short g_tether_timer_resets_l23[] MACRO_ADDR;
extern short g_tether_x_positions_l23[] MACRO_ADDR;
extern float g_camera_l23[];
extern char g_camera_eye_l23[];
extern CollisionHitPart g_tether_hit_result_l23;
extern Moby *g_target_list_l23[];
extern float g_tether_ray_starts_l23[][4], g_tether_pull_offsets_l23[][4];
extern Vec4 g_tether_rope_points_l23[2][20];
extern VecQuad g_tether_end_vec_l23;
extern float g_tether_prev_heights_l23[];
extern Vec4 g_tether_sway_vecs_l23[];
extern float g_tether_heights_l23[];
extern TetherBoltBefore g_tether_hit_headers_l23[];
extern TetherBolt g_tether_hit_nodes_l23[];

extern float g_tether_reach_l23 __attribute__((sda));
extern float g_tether_aim_limit __attribute__((sda));
extern float g_tether_angle_limit_l23 __attribute__((sda));
extern float g_tether_wave_phase_step_l23 __attribute__((sda));
extern float g_tether_wave_amp_start_l23 __attribute__((sda));
extern float g_tether_wave_amp_end_l23 __attribute__((sda));
extern float g_tether_wave_phase_l23 __attribute__((sda));
extern float g_tether_wave_phase_speed_l23 __attribute__((sda));
extern float g_tether_spiral_angle_l23 __attribute__((sda));
extern float g_tether_spiral_speed_l23 __attribute__((sda));
extern float g_tether_spiral_step_l23 __attribute__((sda));
extern float g_tether_second_wave_amp __attribute__((sda));
extern float g_tether_radial_scale_l23 __attribute__((sda));
extern float g_tether_second_wave_phase __attribute__((sda));
extern float g_tether_second_wave_speed __attribute__((sda));
extern float g_tether_second_wave_step __attribute__((sda));
extern float g_tether_noise_min_l23 __attribute__((sda));
extern float g_tether_noise_max_l23 __attribute__((sda));
extern float g_tether_vec_scale_l23 __attribute__((sda));
extern float g_tether_score_weight_l23 __attribute__((sda));
extern int g_tether_color_l23 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether: picks up to two targets near the aim direction, then hangs and animates the chain of points, glow spots and sparks between the hand and the targets. */
void gadget_update_lock_on_tether_l23(Moby *self)
{
    int dual_lock = (&g_weapon_table_l23[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l23 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float v0[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float new_segment[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float sway[4] __attribute__((aligned(16)));
    Moby *caught_mobys[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float node_offsets[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_found, caught_count;
    float best_score = 0.0f, second_score = 0.0f;
    float length_to_a;
    float yaw_jitter, pitch_jitter;
    int n;
    Moby *candidate;
    int list_index;
    float dist, heading_diff, aim_diff, cs, sm, score, proj, angle_score, distance_score;
    float best_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, previous_height, cd;
    int fa2;
    Moby *hit_moby;
    TargetInfo *hit_pvars;
    float *tv, apj;
    TargetInfo *target_a_pvars;
    int an;
    float bpj;
    TargetInfo *target_b_pvars;
    int bn;
    float ksize, kf, zigzag_sign;
    int j1, j2;
    float *q;
    int spin;
    float spark_size, cd2;
    Vec4 *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_wave_phase_l23 = FastAddRotations(g_tether_wave_phase_l23, g_tether_wave_phase_speed_l23);
    g_tether_spiral_angle_l23 = fast_subtract_rotations(g_tether_spiral_angle_l23, g_tether_spiral_speed_l23);
    g_tether_second_wave_phase = FastAddRotations(g_tether_second_wave_phase, g_tether_second_wave_speed);

    if (rope->first_target == 0 || (dual_lock && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            list_index = 0;
            for (candidate = g_target_list_l23[0]; candidate != 0; candidate = g_target_list_l23[++list_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(v0, candidate->position, rope);
                                if (g_spherical_world_l23 != 0) {
                                    proj = FastVecDot(v0, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vb, v0, va);
                                    dist = FastVecLength(vb);
                                } else {
                                    dist = vec_length_xy(v0);
                                }
                                if (!(g_tether_reach_l23 < dist)) {
                                    heading_diff = FastDiffRots(g_camera_l23[0x158 / 4], fast_arc_tan(candidate->position[0] - g_camera_l23[0x140 / 4], candidate->position[1] - g_camera_l23[0x144 / 4]));
                                    if (!(g_tether_angle_limit_l23 < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        aim_diff = 0.0f;
                                        if (g_spherical_world_l23 != 0) {
                                            FastVecSub(va, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(va, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(va, va, vb);
                                            cs = FastVecDot(va, g_hero.moby->rot_rows);
                                            sm = FastVecLength(va);
                                            if (sm == 0.0f)
                                                continue;
                                            aim_diff = (PI / 2) - FastArcSin(cs / sm);
                                        } else {
                                            aim_diff = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_aim_limit < aim_diff)) {
                                                angle_score = (g_tether_angle_limit_l23 - heading_diff) / g_tether_angle_limit_l23;
                                                distance_score = (g_tether_reach_l23 - dist) / g_tether_reach_l23;
                                                score = angle_score * g_tether_score_weight_l23 + distance_score;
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
            if (fast_dec_word_timer(&g_tether_lock_timer_l23) != 0)
                g_tether_lock_timer_l23 = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        best_distance = fast_vec_dist(rope, best->position);
        if (best_distance < g_tether_reach_l23 && best_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l23) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    length_to_a = 0.0f;
    if (rope->first_target != 0) {
        pvars_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(v0, target_a->position);
        FastVecScale(va, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(v0, v0, va);
        length_to_a = fast_vec_dist(rope, v0);
        segment_length = length_to_a * 0.05f;
    }
    if (rope->second_target != 0) {
        pvars_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(va, target_b->position);
        FastVecScale(vb, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(va, va, vb);
        segment_length = (fast_vec_dist(v0, va) + length_to_a) * 0.05f;
    }
    if (dual_lock)
        g_tether_color_l23 = 0x207F20;
    else
        g_tether_color_l23 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit1, self, 0x210000, vb, (&g_weapon_table_l23[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0.3f, 0x10, g_hero.moby, &hit1);
    FastVecSub(aim_dir, rope->end, rope);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(link_offset, aim_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, link_offset, DEG(10));
    }
    hit_found = 0;
    FastVecScale(segment, aim_dir, segment_length);
    caught_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_rope_points_l23[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_rope_points_l23[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_wave_amp_start_l23 + (g_tether_wave_amp_end_l23 - g_tether_wave_amp_start_l23) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l23 + (float)i * g_tether_wave_phase_step_l23));
        height += math_random_signed_float_range(g_tether_noise_min_l23, g_tether_noise_max_l23);
        previous_height = g_tether_prev_heights_l23[i];
        g_tether_prev_heights_l23[i] = height;
        g_tether_rope_points_l23[0][i].f[2] = g_tether_rope_points_l23[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_rope_points_l23[0][i], &g_tether_rope_points_l23[0][i]);
        FastVecSub(link_offset, &g_tether_rope_points_l23[0][i], g_tether_pull_offsets_l23[i]);
        lerp_vector(new_segment, link_offset, segment, 0.85f);
        {
            float cm = FastVecLength(new_segment);
            if (cm == 0.0f) {
                prev = &g_tether_rope_points_l23[0][i - 1];
                qcopy(&g_tether_rope_points_l23[0][i], prev);
            } else {
                FastVecScale(new_segment, new_segment, segment_length / cm);
                FastVecAdd(&g_tether_rope_points_l23[0][i], g_tether_pull_offsets_l23[i], new_segment);
                qcopy(segment, new_segment);
            }
        }
        g_tether_rope_points_l23[0][i].f[2] = g_tether_rope_points_l23[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_rope_points_l23[0][i], g_tether_pull_offsets_l23[i]);
        if (rope->first_target != 0) {
            if (!dual_lock || rope->second_target == 0) {
                FastVecSub(s2B0, v0, &g_tether_rope_points_l23[0][i]);
                length = FastVecLength(s2B0);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        segment_length = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        cd = IntToFloat(0x13 - i);
                        segment_length = length / cd;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(s2B0, s2B0, segment_length / length);
                    lerp_vector(segment, segment, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, va, &g_tether_rope_points_l23[0][i]);
                else
                    FastVecSub(s2B0, v0, &g_tether_rope_points_l23[0][i]);
                length = FastVecLength(s2B0);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        segment_length = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        cd = IntToFloat(9 - i);
                        segment_length = length / cd;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        cd2 = IntToFloat(0x13 - i);
                        segment_length = length / cd2;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(s2B0, s2B0, segment_length / length);
                    lerp_vector(segment, segment, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_spiral_angle_l23 + (float)i * g_tether_spiral_step_l23);
            amp = g_tether_second_wave_amp * FastSin(math_wrap_angle_to_pi(g_tether_second_wave_phase + (float)i * g_tether_second_wave_step));
            qcopy(&g_tether_rope_points_l23[1][i], &g_tether_rope_points_l23[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_heights_l23[i] = height;
            g_tether_rope_points_l23[1][i].f[2] = g_tether_rope_points_l23[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(link_offset[0], link_offset[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l23 * FastCos(angle);
                    sway[0] = FastCos(bearing) * radial;
                    sway[1] = FastSin(bearing) * radial;
                    sway[2] = 0.0f;
                    qcopy_nc(&g_tether_sway_vecs_l23[i], sway);
                }
            }
            FastVecAdd(&g_tether_rope_points_l23[1][i], &g_tether_rope_points_l23[1][i], sway);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_rope_points_l23[1][i], &g_tether_rope_points_l23[0][i]);
            g_tether_rope_points_l23[1][i].f[2] = g_tether_rope_points_l23[1][i].f[2] + g_tether_heights_l23[fa2];
            FastVecAdd(&g_tether_rope_points_l23[1][i], &g_tether_rope_points_l23[1][i], &g_tether_sway_vecs_l23[fa2]);
            qcopy(sway, &g_tether_sway_vecs_l23[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_rope_points_l23[0][i], g_camera_eye_l23);
            if (g_spherical_world_l23 != 0) {
                float cpj = FastVecDot(vb, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(s2B0, ax, cpj);
                    FastVecSub(vb, vb, s2B0);
                }
            } else {
                vb[2] = 0;
            }
            cm2 = FastVecLength(vb);
            if (cm2 == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / cm2);
            vb[3] = HIT_PUSH_MARK;
            qcopy(&hit1, vb);
            hit_found = CollLine(g_tether_ray_starts_l23[i], &g_tether_rope_points_l23[0][i], 0x10, self, 0);
            if (hit_found != 0) {
                hit_moby = g_tether_hit_result_l23.moby;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_target_info(hit_moby);
                    if ((float *)hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else {
                        hit_found = 0;
                        caught_mobys[caught_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_rope_points_l23[0][i], g_tether_hit_result_l23.point);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_tether_hit_result_l23.point);
                    if (g_tether_hit_result_l23.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Give the caught targets their collision back; it was cleared while the chain was being
       traced. */
    for (n = 0; n < caught_count; n++)
        caught_mobys[n]->collision = caught_mobys[n]->pclass->collision;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_end_vec_l23);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, rope->first_target->position, g_camera_eye_l23);
        if (g_spherical_world_l23 != 0) {
            apj = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, self, 0x210000, s2B0, (&g_weapon_table_l23[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)self->oclass;
        an = 5;
        QueueMobyImpact(rope->first_target, &hb.a.r);
        target_a_pvars = moby_get_target_info(rope->first_target);
        if ((float *)target_a_pvars != 0) {
            if (target_a_pvars->max_health == 1)
                an = 1;
        }
        {
            short result = an;
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->second_target->position, g_camera_eye_l23);
        if (g_spherical_world_l23 != 0) {
            bpj = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, self, 0x210000, s2B0, (&g_weapon_table_l23[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)self->oclass;
        bn = 5;
        QueueMobyImpact(rope->second_target, &hb.b.r);
        target_b_pvars = moby_get_target_info(rope->second_target);
        if ((float *)target_b_pvars != 0) {
            if (target_b_pvars->max_health == 1)
                bn = 1;
        }
        {
            short result = bn;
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
        if (FastDecTimer(&g_tether_timers_l23[k]) != 0) {
            g_tether_timers_l23[k] = g_tether_timer_resets_l23[k];
            g_tether_fades_l23[k] = 0;
            yaw_jitter = math_random_signed_float_range(DEG(30), DEG(60));
            pitch_jitter = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(s2B0, aim_dir, ksize);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], pitch_jitter);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], yaw_jitter);
            qcopy(g_tether_hit_nodes_l23[k].points, hb.q);
            zigzag_sign = 1.0f;
            FastVecAdd(&g_tether_hit_nodes_l23[k].points[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_hit_headers_l23[k].points[j1 - 1], g_camera_eye_l23);
                kf = math_random_float_range(DEG(10), DEG(55)) * zigzag_sign;
                zigzag_sign = -zigzag_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_hit_nodes_l23[k].points + j1, &g_tether_hit_headers_l23[k].points[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = node_offsets[j2];
                FastVecSub(q, g_tether_hit_nodes_l23[k].points + j2, &g_tether_hit_headers_l23[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_hit_nodes_l23[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hit_nodes_l23[k].points + j2, &g_tether_hit_headers_l23[k].points[j2 - 1], node_offsets[j2]);
            {
                int x = g_tether_x_positions_l23[k];
                int y = g_tether_timers_l23[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_fades_l23[k] = fade;
            }
        }
    }
    {
        yaw_jitter = math_random_signed_float_range(DEG(30), DEG(60));
        pitch_jitter = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(s2B0, aim_dir, g_tether_vec_scale_l23);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], pitch_jitter);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], yaw_jitter);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.3f, spark_size, g_tether_color_l23 | 0x7F000000, 0, spin, s2B0, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, spark_size * 0.1f, spark_size, g_tether_color_l23 | 0x7F000000, 0, spin, g_zero_vec_l23, 0.0f, 1);
    }
}
