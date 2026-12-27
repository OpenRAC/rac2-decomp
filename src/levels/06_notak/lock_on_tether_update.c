#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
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
#include "structs/tether.h"

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */

extern WeaponRow g_weapon_table_l06[];
extern int g_spherical_world_l06;
extern Vec4 g_zero_vector_l06 MACRO_ADDR;
extern int g_tether_beam_cooldown_l06;
extern short g_tether_slot_timers_l06[] MACRO_ADDR;
extern short g_tether_slot_fades_l06[] MACRO_ADDR;
extern short g_tether_reset_times_l06[] MACRO_ADDR;
extern short g_tether_x_offsets_l06[] MACRO_ADDR;
extern CameraSystem g_camera_l06;
extern CollisionHit g_collision_hit_l06;
extern Moby *g_target_list_l06[];
extern float g_tether_segment_starts_l06[][4], g_tether_chain_steps_l06[][4];
extern Vec4 g_tether_chain_positions_l06[2][20];
extern VecQuad g_tether_end_point_l06;
extern float g_tether_chain_heights_l06[];
extern Vec4 g_tether_chain_offsets_l06[];
extern float g_tether_chain_mirror_heights_l06[];
extern TetherBoltBefore g_tether_spark_points[];
extern TetherBolt g_tether_spark_nodes_l06[];

extern float g_tether_reach_l06 __attribute__((sda));
extern float g_tether_side_limit_l06 __attribute__((sda));
extern float g_tether_angle_limit_l06 __attribute__((sda));
extern float g_tether_wave_phase_step_l06 __attribute__((sda));
extern float g_tether_amp_start_l06 __attribute__((sda));
extern float g_tether_amp_end_l06 __attribute__((sda));
extern float g_tether_height_phase_l06 __attribute__((sda));
extern float g_tether_wave_speed_l06 __attribute__((sda));
extern float g_tether_angle_phase_l06 __attribute__((sda));
extern float g_tether_twist_speed_l06 __attribute__((sda));
extern float g_tether_twist_step __attribute__((sda));
extern float g_tether_ripple_amp_l06 __attribute__((sda));
extern float g_tether_radial_scale_l06 __attribute__((sda));
extern float g_tether_wave_phase_l06 __attribute__((sda));
extern float g_tether_ripple_speed_l06 __attribute__((sda));
extern float g_tether_ripple_step __attribute__((sda));
extern float g_tether_jitter_min_l06 __attribute__((sda));
extern float g_tether_jitter_max_l06 __attribute__((sda));
extern float g_tether_aim_scale_l06 __attribute__((sda));
extern float g_tether_angle_weight_l06 __attribute__((sda));
extern int g_beam_halo_color_l06 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether: it picks up to two targets in front of the player and stretches a rope of twenty points to them, with sparks. */
void lock_on_tether_update_l06(Moby *self)
{
    int dual_lock = (&g_weapon_table_l06[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l06 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float first_point[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo probe __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float next_step[4] __attribute__((aligned(16)));
    float step_dir[4] __attribute__((aligned(16)));
    float sway[4] __attribute__((aligned(16)));
    Moby *passthrough_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_something, passthrough_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float lock_distance;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int cand_index;
    float dist, aim_angle, side_angle, cs, flat_length, score, proj, fa, fb;
    float first_distance;
    TargetInfo *first_pvars;
    TargetInfo *second_pvars;
    Moby *first_target, *second_target;
    float length, blend;
    float amp, height, angle, old, cd;
    int fa2;
    Moby *hit_target;
    TargetInfo *hit_pvars;
    float *tv, apj;
    TargetInfo *ainfo;
    int an;
    float bpj;
    TargetInfo *binfo;
    int bn;
    float ksize, kf, kink_sign;
    int spark_idx, jitter_idx;
    float *offset;
    int spin;
    float spot_size, cd2;
    Vec4 *prev;
    float proj2, dir_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l06 = FastAddRotations(g_tether_height_phase_l06, g_tether_wave_speed_l06);
    g_tether_angle_phase_l06 = fast_subtract_rotations(g_tether_angle_phase_l06, g_tether_twist_speed_l06);
    g_tether_wave_phase_l06 = FastAddRotations(g_tether_wave_phase_l06, g_tether_ripple_speed_l06);

    if (rope->first_target == 0 || (dual_lock && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            cand_index = 0;
            for (candidate = g_target_list_l06[0]; candidate != 0; candidate = g_target_list_l06[++cand_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(first_point, candidate->position, rope);
                                if (g_spherical_world_l06 != 0) {
                                    proj = FastVecDot(first_point, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vb, first_point, va);
                                    dist = FastVecLength(vb);
                                } else {
                                    dist = vec_length_xy(first_point);
                                }
                                if (!(g_tether_reach_l06 < dist)) {
                                    aim_angle = FastDiffRots(g_camera_l06.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l06.pos[0], candidate->position[1] - g_camera_l06.pos[1]));
                                    if (!(g_tether_angle_limit_l06 < aim_angle)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l06 != 0) {
                                            FastVecSub(va, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(va, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(va, va, vb);
                                            cs = FastVecDot(va, g_hero.moby->rot_rows);
                                            flat_length = FastVecLength(va);
                                            if (flat_length == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(cs / flat_length);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_side_limit_l06 < side_angle)) {
                                                fa = (g_tether_angle_limit_l06 - aim_angle) / g_tether_angle_limit_l06;
                                                fb = (g_tether_reach_l06 - dist) / g_tether_reach_l06;
                                                score = fa * g_tether_angle_weight_l06 + fb;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l06) != 0)
                g_tether_beam_cooldown_l06 = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best->position);
        if (first_distance < g_tether_reach_l06 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l06) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    lock_distance = 0.0f;
    if (rope->first_target != 0) {
        first_pvars = moby_get_target_info(rope->first_target);
        first_target = rope->first_target;
        qcopy(first_point, first_target->position);
        FastVecScale(va, first_target->rot_rows[2], first_pvars->aim_height);
        FastVecAdd(first_point, first_point, va);
        lock_distance = fast_vec_dist(rope, first_point);
        segment_length = lock_distance * 0.05f;
    }
    if (rope->second_target != 0) {
        second_pvars = moby_get_target_info(rope->second_target);
        second_target = rope->second_target;
        qcopy(va, second_target->position);
        FastVecScale(vb, second_target->rot_rows[2], second_pvars->aim_height);
        FastVecAdd(va, va, vb);
        segment_length = (fast_vec_dist(first_point, va) + lock_distance) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l06 = 0x207F20;
    else
        g_beam_halo_color_l06 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&probe, self, 0x210000, vb, (&g_weapon_table_l06[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    probe.kind = 5;
    probe.strength = 1;
    probe.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0.3f, 0x10, g_hero.moby, &probe);
    FastVecSub(aim_dir, rope->end, rope);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(segment, aim_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, segment, DEG(10));
    }
    hit_something = 0;
    FastVecScale(step_dir, aim_dir, segment_length);
    passthrough_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l06[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l06[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l06 + (g_tether_amp_end_l06 - g_tether_amp_start_l06) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l06 + (float)i * g_tether_wave_phase_step_l06));
        height += math_random_signed_float_range(g_tether_jitter_min_l06, g_tether_jitter_max_l06);
        old = g_tether_chain_heights_l06[i];
        g_tether_chain_heights_l06[i] = height;
        g_tether_chain_positions_l06[0][i].f[2] = g_tether_chain_positions_l06[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l06[0][i], &g_tether_chain_positions_l06[0][i]);
        FastVecSub(segment, &g_tether_chain_positions_l06[0][i], g_tether_chain_steps_l06[i]);
        lerp_vector(next_step, segment, step_dir, 0.85f);
        {
            float cm = FastVecLength(next_step);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l06[0][i - 1];
                qcopy(&g_tether_chain_positions_l06[0][i], prev);
            } else {
                FastVecScale(next_step, next_step, segment_length / cm);
                FastVecAdd(&g_tether_chain_positions_l06[0][i], g_tether_chain_steps_l06[i], next_step);
                qcopy(step_dir, next_step);
            }
        }
        g_tether_chain_positions_l06[0][i].f[2] = g_tether_chain_positions_l06[0][i].f[2] + height;
        FastVecSub(segment, &g_tether_chain_positions_l06[0][i], g_tether_chain_steps_l06[i]);
        if (rope->first_target != 0) {
            if (!dual_lock || rope->second_target == 0) {
                FastVecSub(scratch, first_point, &g_tether_chain_positions_l06[0][i]);
                length = FastVecLength(scratch);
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
                    FastVecScale(scratch, scratch, segment_length / length);
                    lerp_vector(step_dir, step_dir, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, va, &g_tether_chain_positions_l06[0][i]);
                else
                    FastVecSub(scratch, first_point, &g_tether_chain_positions_l06[0][i]);
                length = FastVecLength(scratch);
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
                    FastVecScale(scratch, scratch, segment_length / length);
                    lerp_vector(step_dir, step_dir, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l06 + (float)i * g_tether_twist_step);
            amp = g_tether_ripple_amp_l06 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l06 + (float)i * g_tether_ripple_step));
            qcopy(&g_tether_chain_positions_l06[1][i], &g_tether_chain_positions_l06[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l06[i] = height;
            g_tether_chain_positions_l06[1][i].f[2] = g_tether_chain_positions_l06[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(segment[0], segment[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l06 * FastCos(angle);
                    sway[0] = FastCos(bearing) * radial;
                    sway[1] = FastSin(bearing) * radial;
                    sway[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l06[i], sway);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l06[1][i], &g_tether_chain_positions_l06[1][i], sway);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l06[1][i], &g_tether_chain_positions_l06[0][i]);
            g_tether_chain_positions_l06[1][i].f[2] = g_tether_chain_positions_l06[1][i].f[2] + g_tether_chain_mirror_heights_l06[fa2];
            FastVecAdd(&g_tether_chain_positions_l06[1][i], &g_tether_chain_positions_l06[1][i], &g_tether_chain_offsets_l06[fa2]);
            qcopy(sway, &g_tether_chain_offsets_l06[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l06[0][i], g_camera_l06.pos);
            if (g_spherical_world_l06 != 0) {
                float cpj = FastVecDot(vb, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(vb, vb, scratch);
                }
            } else {
                vb[2] = 0;
            }
            dir_length = FastVecLength(vb);
            if (dir_length == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / dir_length);
            vb[3] = HIT_PUSH_MARK;
            qcopy(&probe, vb);
            hit_something = CollLine(g_tether_segment_starts_l06[i], &g_tether_chain_positions_l06[0][i], 0x10, self, 0);
            if (hit_something != 0) {
                hit_target = (Moby *)g_collision_hit_l06.moby;
                if (hit_target != 0) {
                    hit_pvars = moby_get_target_info(hit_target);
                    if ((float *)hit_pvars == 0) {
                        QueueMobyImpact(hit_target, &probe);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &probe);
                    } else {
                        hit_something = 0;
                        passthrough_targets[passthrough_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_something != 0) {
                    qcopy(&g_tether_chain_positions_l06[0][i], g_collision_hit_l06.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l06.point.f);
                    if ((Moby *)g_collision_hit_l06.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < passthrough_count; n++)
        passthrough_targets[n]->collision = passthrough_targets[n]->pclass->collision;
    if (hit_something == 0)
        qcopy(rope->end, &g_tether_end_point_l06);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hit_buf.q;
        FastVecSub(scratch, rope->first_target->position, g_camera_l06.pos);
        if (g_spherical_world_l06 != 0) {
            apj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(scratch, scratch, tv);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_weapon_table_l06[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        an = 5;
        QueueMobyImpact(rope->first_target, &hit_buf.a.r);
        ainfo = moby_get_target_info(rope->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                an = 1;
        }
        {
            short result = an;
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, rope->second_target->position, g_camera_l06.pos);
        if (g_spherical_world_l06 != 0) {
            bpj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_weapon_table_l06[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        bn = 5;
        QueueMobyImpact(rope->second_target, &hit_buf.b.r);
        binfo = moby_get_target_info(rope->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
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
                qcopy(hit_buf.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hit_buf.q, rope->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l06[k]) != 0) {
            g_tether_slot_timers_l06[k] = g_tether_reset_times_l06[k];
            g_tether_slot_fades_l06[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, aim_dir, ksize);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
            qcopy(g_tether_spark_nodes_l06[k].points, hit_buf.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_spark_nodes_l06[k].points[1], hit_buf.q, scratch);
            for (spark_idx = 2; spark_idx < 5; spark_idx++) {
                FastVecSub(hit_buf.q + 4, &g_tether_spark_points[k].points[spark_idx - 1], g_camera_l06.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_spark_nodes_l06[k].points + spark_idx, &g_tether_spark_points[k].points[spark_idx - 1], scratch);
            }
        } else {
            for (jitter_idx = 1; jitter_idx < 5; jitter_idx++) {
                offset = jitter[jitter_idx];
                FastVecSub(offset, g_tether_spark_nodes_l06[k].points + jitter_idx, &g_tether_spark_points[k].points[jitter_idx - 1]);
                offset[0] = offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                offset[1] = offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                offset[2] = offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_spark_nodes_l06[k].points, hit_buf.q);
            for (jitter_idx = 1; jitter_idx < 5; jitter_idx++)
                FastVecAdd(g_tether_spark_nodes_l06[k].points + jitter_idx, &g_tether_spark_points[k].points[jitter_idx - 1], jitter[jitter_idx]);
            {
                int x = g_tether_x_offsets_l06[k];
                int y = g_tether_slot_timers_l06[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_slot_fades_l06[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, aim_dir, g_tether_aim_scale_l06);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, spot_size * 0.3f, spot_size, g_beam_halo_color_l06 | 0x7F000000, 0, spin, scratch, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, spot_size * 0.15f, spot_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, spot_size * 0.1f, spot_size, g_beam_halo_color_l06 | 0x7F000000, 0, spin, &g_zero_vector_l06, 0.0f, 1);
    }
}
