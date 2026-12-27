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

extern WeaponRow g_weapon_table_l02[];
extern int g_spherical_world_l02;
extern Vec4 g_zero_vector_l02 MACRO_ADDR;
extern int g_tether_beam_cooldown_l02;
extern short g_tether_slot_timers_l02[] MACRO_ADDR;
extern short g_tether_marker_fade[] MACRO_ADDR;
extern short g_tether_reset_times_l02[] MACRO_ADDR;
extern short g_tether_x_offsets_l02[] MACRO_ADDR;
extern CameraSystem g_camera_l02;
extern CollisionHit g_collision_hit_l02;
extern Moby *g_target_list_l02[];
extern float g_tether_line_starts_l02[][4], g_tether_chain_steps_l02[][4];
extern Vec4 g_tether_chain_positions_l02[2][20];
extern VecQuad g_tether_end_point_l02;
extern float g_tether_chain_heights_l02[];
extern Vec4 g_tether_chain_offsets_l02[];
extern float g_tether_chain_mirror_heights_l02[];
extern TetherBoltBefore g_tether_headers_l02[];
extern TetherBolt g_tether_nodes_l02[];

extern float g_tether_reach_l02 __attribute__((sda));
extern float g_tether_side_limit_l02 __attribute__((sda));
extern float g_tether_angle_limit_l02 __attribute__((sda));
extern float g_tether_wave_spacing_l02 __attribute__((sda));
extern float g_tether_amp_start_l02 __attribute__((sda));
extern float g_tether_amp_end_l02 __attribute__((sda));
extern float g_tether_height_phase_l02 __attribute__((sda));
extern float g_tether_wave_speed_l02 __attribute__((sda));
extern float g_tether_angle_phase_l02 __attribute__((sda));
extern float g_tether_spiral_speed_l02 __attribute__((sda));
extern float g_tether_spiral_spacing_l02 __attribute__((sda));
extern float g_tether_second_amp_l02 __attribute__((sda));
extern float g_tether_radial_scale_l02 __attribute__((sda));
extern float g_tether_wave_phase_l02 __attribute__((sda));
extern float g_tether_second_speed_l02 __attribute__((sda));
extern float g_tether_second_spacing_l02 __attribute__((sda));
extern float g_tether_jitter_min_l02 __attribute__((sda));
extern float g_tether_jitter_max_l02 __attribute__((sda));
extern float g_tether_vec_scale_l02 __attribute__((sda));
extern float g_tether_score_weight_l02 __attribute__((sda));
extern int g_beam_halo_color_l02 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether: picks up to two targets, swings the twenty-point rope toward them, bends it around obstacles and adds the glow spots and sparks. */
void lock_on_tether_update_l02(Moby *self)
{
    int dual_lock = (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l02 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float first_point[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo impact __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float from_base[4] __attribute__((aligned(16)));
    float blended_step[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float side_offset[4] __attribute__((aligned(16)));
    Moby *passed_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } lock_hits __attribute__((aligned(16)));
    float node_offsets[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_obstacle, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_length;
    float spread_angle, tilt_angle;
    int passed_index;
    Moby *candidate;
    int scan_index;
    float target_dist, view_angle, hero_angle, cs, sm, score, proj, angle_score, range_score;
    float dist_to_best;
    TargetInfo *first_info;
    TargetInfo *second_info;
    Moby *first_target, *second_target;
    float length, blend;
    float amp, height, angle, previous_height, cd;
    int fa2;
    Moby *hit_target;
    TargetInfo *hit_info;
    float *tv, apj;
    TargetInfo *first_hit_info;
    int first_cooldown;
    float bpj;
    TargetInfo *second_hit_info;
    int second_cooldown;
    float ksize, kf, zigzag_sign;
    int node, joint;
    float *node_offset;
    int spin;
    float tsize, cd2;
    Vec4 *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l02 = FastAddRotations(g_tether_height_phase_l02, g_tether_wave_speed_l02);
    g_tether_angle_phase_l02 = fast_subtract_rotations(g_tether_angle_phase_l02, g_tether_spiral_speed_l02);
    g_tether_wave_phase_l02 = FastAddRotations(g_tether_wave_phase_l02, g_tether_second_speed_l02);

    if (rope->first_target == 0 || (dual_lock && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            scan_index = 0;
            for (candidate = g_target_list_l02[0]; candidate != 0; candidate = g_target_list_l02[++scan_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(first_point, candidate->position, rope);
                                if (g_spherical_world_l02 != 0) {
                                    proj = FastVecDot(first_point, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vb, first_point, va);
                                    target_dist = FastVecLength(vb);
                                } else {
                                    target_dist = vec_length_xy(first_point);
                                }
                                if (!(g_tether_reach_l02 < target_dist)) {
                                    view_angle = FastDiffRots(g_camera_l02.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l02.pos[0], candidate->position[1] - g_camera_l02.pos[1]));
                                    if (!(g_tether_angle_limit_l02 < view_angle)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        hero_angle = 0.0f;
                                        if (g_spherical_world_l02 != 0) {
                                            FastVecSub(va, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(va, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(va, va, vb);
                                            cs = FastVecDot(va, g_hero.moby->rot_rows);
                                            sm = FastVecLength(va);
                                            if (sm == 0.0f)
                                                continue;
                                            hero_angle = (PI / 2) - FastArcSin(cs / sm);
                                        } else {
                                            hero_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_side_limit_l02 < hero_angle)) {
                                                angle_score = (g_tether_angle_limit_l02 - view_angle) / g_tether_angle_limit_l02;
                                                range_score = (g_tether_reach_l02 - target_dist) / g_tether_reach_l02;
                                                score = angle_score * g_tether_score_weight_l02 + range_score;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l02) != 0)
                g_tether_beam_cooldown_l02 = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        dist_to_best = fast_vec_dist(rope, best->position);
        if (dist_to_best < g_tether_reach_l02 && dist_to_best + fast_vec_dist(best->position, second->position) < g_tether_reach_l02) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    first_length = 0.0f;
    if (rope->first_target != 0) {
        first_info = moby_get_target_info(rope->first_target);
        first_target = rope->first_target;
        qcopy(first_point, first_target->position);
        FastVecScale(va, first_target->rot_rows[2], first_info->aim_height);
        FastVecAdd(first_point, first_point, va);
        first_length = fast_vec_dist(rope, first_point);
        reach = first_length * 0.05f;
    }
    if (rope->second_target != 0) {
        second_info = moby_get_target_info(rope->second_target);
        second_target = rope->second_target;
        qcopy(va, second_target->position);
        FastVecScale(vb, second_target->rot_rows[2], second_info->aim_height);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(first_point, va) + first_length) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l02 = 0x207F20;
    else
        g_beam_halo_color_l02 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&impact, self, 0x210000, vb, (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    impact.kind = 5;
    impact.strength = 1;
    impact.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0.3f, 0x10, g_hero.moby, &impact);
    FastVecSub(aim_dir, rope->end, rope);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(from_base, aim_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, from_base, DEG(10));
    }
    hit_obstacle = 0;
    FastVecScale(step, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l02[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l02[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l02 + (g_tether_amp_end_l02 - g_tether_amp_start_l02) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l02 + (float)i * g_tether_wave_spacing_l02));
        height += math_random_signed_float_range(g_tether_jitter_min_l02, g_tether_jitter_max_l02);
        previous_height = g_tether_chain_heights_l02[i];
        g_tether_chain_heights_l02[i] = height;
        g_tether_chain_positions_l02[0][i].f[2] = g_tether_chain_positions_l02[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_chain_positions_l02[0][i], &g_tether_chain_positions_l02[0][i]);
        FastVecSub(from_base, &g_tether_chain_positions_l02[0][i], g_tether_chain_steps_l02[i]);
        lerp_vector(blended_step, from_base, step, 0.85f);
        {
            float step_length = FastVecLength(blended_step);
            if (step_length == 0.0f) {
                prev = &g_tether_chain_positions_l02[0][i - 1];
                qcopy(&g_tether_chain_positions_l02[0][i], prev);
            } else {
                FastVecScale(blended_step, blended_step, reach / step_length);
                FastVecAdd(&g_tether_chain_positions_l02[0][i], g_tether_chain_steps_l02[i], blended_step);
                qcopy(step, blended_step);
            }
        }
        g_tether_chain_positions_l02[0][i].f[2] = g_tether_chain_positions_l02[0][i].f[2] + height;
        FastVecSub(from_base, &g_tether_chain_positions_l02[0][i], g_tether_chain_steps_l02[i]);
        if (rope->first_target != 0) {
            if (!dual_lock || rope->second_target == 0) {
                FastVecSub(scratch, first_point, &g_tether_chain_positions_l02[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        cd = IntToFloat(0x13 - i);
                        reach = length / cd;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(step, step, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, va, &g_tether_chain_positions_l02[0][i]);
                else
                    FastVecSub(scratch, first_point, &g_tether_chain_positions_l02[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        cd = IntToFloat(9 - i);
                        reach = length / cd;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        cd2 = IntToFloat(0x13 - i);
                        reach = length / cd2;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(step, step, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l02 + (float)i * g_tether_spiral_spacing_l02);
            amp = g_tether_second_amp_l02 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l02 + (float)i * g_tether_second_spacing_l02));
            qcopy(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l02[i] = height;
            g_tether_chain_positions_l02[1][i].f[2] = g_tether_chain_positions_l02[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(from_base[0], from_base[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l02 * FastCos(angle);
                    side_offset[0] = FastCos(bearing) * radial;
                    side_offset[1] = FastSin(bearing) * radial;
                    side_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l02[i], side_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[1][i], side_offset);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[0][i]);
            g_tether_chain_positions_l02[1][i].f[2] = g_tether_chain_positions_l02[1][i].f[2] + g_tether_chain_mirror_heights_l02[fa2];
            FastVecAdd(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[1][i], &g_tether_chain_offsets_l02[fa2]);
            qcopy(side_offset, &g_tether_chain_offsets_l02[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l02[0][i], g_camera_l02.pos);
            if (g_spherical_world_l02 != 0) {
                float cpj = FastVecDot(vb, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(vb, vb, scratch);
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
            qcopy(&impact, vb);
            hit_obstacle = CollLine(g_tether_line_starts_l02[i], &g_tether_chain_positions_l02[0][i], 0x10, self, 0);
            if (hit_obstacle != 0) {
                hit_target = (Moby *)g_collision_hit_l02.moby;
                if (hit_target != 0) {
                    hit_info = moby_get_target_info(hit_target);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_target, &impact);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &impact);
                    } else {
                        hit_obstacle = 0;
                        passed_targets[passed_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_obstacle != 0) {
                    qcopy(&g_tether_chain_positions_l02[0][i], g_collision_hit_l02.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l02.point.f);
                    if ((Moby *)g_collision_hit_l02.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word cleared above on the targets the rope passed through. */
    for (passed_index = 0; passed_index < passed_count; passed_index++)
        passed_targets[passed_index]->collision = passed_targets[passed_index]->pclass->collision;
    if (hit_obstacle == 0)
        qcopy(rope->end, &g_tether_end_point_l02);
    /* A locked target is hit again only when both of its halfwords (h40 and h44, or h42 and h46)
       are zero. */
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = lock_hits.q;
        FastVecSub(scratch, rope->first_target->position, g_camera_l02.pos);
        if (g_spherical_world_l02 != 0) {
            apj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(scratch, scratch, tv);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&lock_hits.a.r, self, 0x210000, scratch, (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        lock_hits.a.r.kind = 5;
        lock_hits.a.r.strength = 3;
        lock_hits.a.r.source_class = (unsigned short)self->oclass;
        first_cooldown = 5;
        QueueMobyImpact(rope->first_target, &lock_hits.a.r);
        first_hit_info = moby_get_target_info(rope->first_target);
        if ((float *)first_hit_info != 0) {
            if (first_hit_info->max_health == 1)
                first_cooldown = 1;
        }
        {
            short result = first_cooldown;
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, rope->second_target->position, g_camera_l02.pos);
        if (g_spherical_world_l02 != 0) {
            bpj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(lock_hits.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(scratch, scratch, lock_hits.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&lock_hits.b.r, self, 0x210000, scratch, (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        lock_hits.b.r.kind = 5;
        lock_hits.b.r.strength = 3;
        lock_hits.b.r.source_class = (unsigned short)self->oclass;
        second_cooldown = 5;
        QueueMobyImpact(rope->second_target, &lock_hits.b.r);
        second_hit_info = moby_get_target_info(rope->second_target);
        if ((float *)second_hit_info != 0) {
            if (second_hit_info->max_health == 1)
                second_cooldown = 1;
        }
        {
            short result = second_cooldown;
            rope->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(lock_hits.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(lock_hits.q, rope->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l02[k]) != 0) {
            g_tether_slot_timers_l02[k] = g_tether_reset_times_l02[k];
            g_tether_marker_fade[k] = 0;
            spread_angle = math_random_signed_float_range(DEG(30), DEG(60));
            tilt_angle = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, aim_dir, ksize);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], tilt_angle);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], spread_angle);
            qcopy(g_tether_nodes_l02[k].points, lock_hits.q);
            zigzag_sign = 1.0f;
            FastVecAdd(&g_tether_nodes_l02[k].points[1], lock_hits.q, scratch);
            for (node = 2; node < 5; node++) {
                FastVecSub(lock_hits.q + 4, &g_tether_headers_l02[k].points[node - 1], g_camera_l02.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * zigzag_sign;
                zigzag_sign = -zigzag_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, lock_hits.q + 4, kf);
                FastVecAdd(g_tether_nodes_l02[k].points + node, &g_tether_headers_l02[k].points[node - 1], scratch);
            }
        } else {
            for (joint = 1; joint < 5; joint++) {
                node_offset = node_offsets[joint];
                FastVecSub(node_offset, g_tether_nodes_l02[k].points + joint, &g_tether_headers_l02[k].points[joint - 1]);
                node_offset[0] = node_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                node_offset[1] = node_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                node_offset[2] = node_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_nodes_l02[k].points, lock_hits.q);
            for (joint = 1; joint < 5; joint++)
                FastVecAdd(g_tether_nodes_l02[k].points + joint, &g_tether_headers_l02[k].points[joint - 1], node_offsets[joint]);
            {
                int x = g_tether_x_offsets_l02[k];
                int y = g_tether_slot_timers_l02[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_marker_fade[k] = fade;
            }
        }
    }
    {
        spread_angle = math_random_signed_float_range(DEG(30), DEG(60));
        tilt_angle = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, aim_dir, g_tether_vec_scale_l02);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], tilt_angle);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], spread_angle);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, tsize * 0.3f, tsize, g_beam_halo_color_l02 | 0x7F000000, 0, spin, scratch, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, scratch, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, tsize * 0.1f, tsize, g_beam_halo_color_l02 | 0x7F000000, 0, spin, &g_zero_vector_l02, 0.0f, 1);
    }
}
