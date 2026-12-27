#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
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
extern float g_tether_l02_line_starts[][4], g_tether_chain_steps_l02[][4];
extern Vec4 g_tether_chain_positions_l02[2][20];
extern VecQuad g_tether_l02_end_point;
extern float g_tether_chain_heights_l02[];
extern Vec4 g_tether_chain_offsets_l02[];
extern float g_tether_chain_mirror_heights_l02[];
extern TetherBoltBefore g_tether_l02_headers[];
extern TetherBolt g_tether_l02_nodes[];

extern float g_tether_reach_l02 __attribute__((sda));
extern float g_tether_l02_side_limit __attribute__((sda));
extern float g_tether_l02_angle_limit __attribute__((sda));
extern float g_tether_l02_wave_spacing __attribute__((sda));
extern float g_tether_l02_amp_start __attribute__((sda));
extern float g_tether_l02_amp_end __attribute__((sda));
extern float g_tether_height_phase_l02 __attribute__((sda));
extern float g_tether_l02_wave_speed __attribute__((sda));
extern float g_tether_angle_phase_l02 __attribute__((sda));
extern float g_tether_l02_spiral_speed __attribute__((sda));
extern float g_tether_l02_spiral_spacing __attribute__((sda));
extern float g_tether_l02_second_amp __attribute__((sda));
extern float g_tether_l02_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l02 __attribute__((sda));
extern float g_tether_l02_second_speed __attribute__((sda));
extern float g_tether_l02_second_spacing __attribute__((sda));
extern float g_tether_l02_jitter_min __attribute__((sda));
extern float g_tether_l02_jitter_max __attribute__((sda));
extern float g_tether_l02_vec_scale __attribute__((sda));
extern float g_tether_l02_score_weight __attribute__((sda));
extern int g_beam_halo_color_l02 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

void lock_l02_on_tether_update_pal(Moby *self)
{
    int locked = (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l02 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float v0[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float v60[4] __attribute__((aligned(16)));
    float v70[4] __attribute__((aligned(16)));
    float v80[4] __attribute__((aligned(16)));
    float v90[4] __attribute__((aligned(16)));
    float vA0[4] __attribute__((aligned(16)));
    Moby *held[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_something, held_count;
    float best_score = 0.0f, second_score = 0.0f;
    float len;
    float angle0, angle1;
    int held_index;
    Moby *candidate;
    int scan_index;
    float dist, ang, side_angle, cs, sm, score, proj, fa, fb;
    float dist_to_best;
    TargetInfo *ia;
    TargetInfo *ib;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int fa2;
    Moby *hit_target;
    TargetInfo *hit_info;
    float *tv, apj;
    TargetInfo *ainfo;
    int an;
    float bpj;
    TargetInfo *binfo;
    int bn;
    float ksize, kf, ks;
    int j1, j2;
    float *q;
    int spin;
    float tsize, cd2;
    Vec4 *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l02 = FastAddRotations(g_tether_height_phase_l02, g_tether_l02_wave_speed);
    g_tether_angle_phase_l02 = fast_subtract_rotations(g_tether_angle_phase_l02, g_tether_l02_spiral_speed);
    g_tether_wave_phase_l02 = FastAddRotations(g_tether_wave_phase_l02, g_tether_l02_second_speed);

    if (rope->first_target == 0 || (locked && rope->second_target == 0)) {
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
                                FastVecSub(v0, candidate->position, rope);
                                if (g_spherical_world_l02 != 0) {
                                    proj = FastVecDot(v0, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vb, v0, va);
                                    dist = FastVecLength(vb);
                                } else {
                                    dist = vec_length_xy(v0);
                                }
                                if (!(g_tether_reach_l02 < dist)) {
                                    ang = FastDiffRots(g_camera_l02.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l02.pos[0], candidate->position[1] - g_camera_l02.pos[1]));
                                    if (!(g_tether_l02_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l02 != 0) {
                                            FastVecSub(va, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(va, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(va, va, vb);
                                            cs = FastVecDot(va, g_hero.moby->rot_rows);
                                            sm = FastVecLength(va);
                                            if (sm == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(cs / sm);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_l02_side_limit < side_angle)) {
                                                fa = (g_tether_l02_angle_limit - ang) / g_tether_l02_angle_limit;
                                                fb = (g_tether_reach_l02 - dist) / g_tether_reach_l02;
                                                score = fa * g_tether_l02_score_weight + fb;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l02) != 0)
                g_tether_beam_cooldown_l02 = 8;
        }
    }
    if (second != 0 && locked) {
        dist_to_best = fast_vec_dist(rope, best->position);
        if (dist_to_best < g_tether_reach_l02 && dist_to_best + fast_vec_dist(best->position, second->position) < g_tether_reach_l02) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    len = 0.0f;
    if (rope->first_target != 0) {
        ia = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(v0, target_a->position);
        FastVecScale(va, target_a->rot_rows[2], ia->aim_height);
        FastVecAdd(v0, v0, va);
        len = fast_vec_dist(rope, v0);
        reach = len * 0.05f;
    }
    if (rope->second_target != 0) {
        ib = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(va, target_b->position);
        FastVecScale(vb, target_b->rot_rows[2], ib->aim_height);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(v0, va) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l02 = 0x207F20;
    else
        g_beam_halo_color_l02 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit1, self, 0x210000, vb, (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero.moby, &hit1, 0.3f);
    FastVecSub(v60, rope->end, rope);
    vec_scale_to_length(v60, v60, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(v70, v60, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(v60, v60, v70, DEG(10));
    }
    hit_something = 0;
    FastVecScale(v90, v60, reach);
    held_count = 0;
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
        amp = g_tether_l02_amp_start + (g_tether_l02_amp_end - g_tether_l02_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l02 + (float)i * g_tether_l02_wave_spacing));
        height += math_random_signed_float_range(g_tether_l02_jitter_min, g_tether_l02_jitter_max);
        old = g_tether_chain_heights_l02[i];
        g_tether_chain_heights_l02[i] = height;
        g_tether_chain_positions_l02[0][i].f[2] = g_tether_chain_positions_l02[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l02[0][i], &g_tether_chain_positions_l02[0][i]);
        FastVecSub(v70, &g_tether_chain_positions_l02[0][i], g_tether_chain_steps_l02[i]);
        lerp_vector(v80, v70, v90, 0.85f);
        {
            float cm = FastVecLength(v80);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l02[0][i - 1];
                qcopy(&g_tether_chain_positions_l02[0][i], prev);
            } else {
                FastVecScale(v80, v80, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l02[0][i], g_tether_chain_steps_l02[i], v80);
                qcopy(v90, v80);
            }
        }
        g_tether_chain_positions_l02[0][i].f[2] = g_tether_chain_positions_l02[0][i].f[2] + height;
        FastVecSub(v70, &g_tether_chain_positions_l02[0][i], g_tether_chain_steps_l02[i]);
        if (rope->first_target != 0) {
            if (!locked || rope->second_target == 0) {
                FastVecSub(s2B0, v0, &g_tether_chain_positions_l02[0][i]);
                length = FastVecLength(s2B0);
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
                    FastVecScale(s2B0, s2B0, reach / length);
                    lerp_vector(v90, v90, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, va, &g_tether_chain_positions_l02[0][i]);
                else
                    FastVecSub(s2B0, v0, &g_tether_chain_positions_l02[0][i]);
                length = FastVecLength(s2B0);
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
                    FastVecScale(s2B0, s2B0, reach / length);
                    lerp_vector(v90, v90, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l02 + (float)i * g_tether_l02_spiral_spacing);
            amp = g_tether_l02_second_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l02 + (float)i * g_tether_l02_second_spacing));
            qcopy(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l02[i] = height;
            g_tether_chain_positions_l02[1][i].f[2] = g_tether_chain_positions_l02[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(v70[0], v70[1]), DEG(90));
                {
                    float radial = g_tether_l02_radial_scale * FastCos(angle);
                    vA0[0] = FastCos(bearing) * radial;
                    vA0[1] = FastSin(bearing) * radial;
                    vA0[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l02[i], vA0);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[1][i], vA0);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[0][i]);
            g_tether_chain_positions_l02[1][i].f[2] = g_tether_chain_positions_l02[1][i].f[2] + g_tether_chain_mirror_heights_l02[fa2];
            FastVecAdd(&g_tether_chain_positions_l02[1][i], &g_tether_chain_positions_l02[1][i], &g_tether_chain_offsets_l02[fa2]);
            qcopy(vA0, &g_tether_chain_offsets_l02[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l02[0][i], g_camera_l02.pos);
            if (g_spherical_world_l02 != 0) {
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
            hit_something = CollLine(g_tether_l02_line_starts[i], &g_tether_chain_positions_l02[0][i], 0x10, self, 0);
            if (hit_something != 0) {
                hit_target = (Moby *)g_collision_hit_l02.moby;
                if (hit_target != 0) {
                    hit_info = moby_get_target_info(hit_target);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_target, &hit1);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &hit1);
                    } else {
                        hit_something = 0;
                        held[held_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_something != 0) {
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
    for (held_index = 0; held_index < held_count; held_index++)
        held[held_index]->collision = held[held_index]->pclass->collision;
    if (hit_something == 0)
        qcopy(rope->end, &g_tether_l02_end_point);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, rope->first_target->position, g_camera_l02.pos);
        if (g_spherical_world_l02 != 0) {
            apj = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, self, 0x210000, s2B0, (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)self->oclass;
        an = 5;
        QueueMobyImpact(rope->first_target, &hb.a.r);
        ainfo = moby_get_target_info(rope->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                an = 1;
        }
        {
            short result = PAL_FRAMES(an);
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->second_target->position, g_camera_l02.pos);
        if (g_spherical_world_l02 != 0) {
            bpj = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, self, 0x210000, s2B0, (&g_weapon_table_l02[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)self->oclass;
        bn = 5;
        QueueMobyImpact(rope->second_target, &hb.b.r);
        binfo = moby_get_target_info(rope->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                bn = 1;
        }
        {
            short result = PAL_FRAMES(bn);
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
        if (FastDecTimer(&g_tether_slot_timers_l02[k]) != 0) {
            g_tether_slot_timers_l02[k] = PAL_FRAMES(g_tether_reset_times_l02[k]);
            g_tether_marker_fade[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(s2B0, v60, ksize);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
            qcopy(g_tether_l02_nodes[k].points, hb.q);
            ks = 1.0f;
            FastVecAdd(&g_tether_l02_nodes[k].points[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_l02_headers[k].points[j1 - 1], g_camera_l02.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * ks;
                ks = -ks;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_l02_nodes[k].points + j1, &g_tether_l02_headers[k].points[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = tmp[j2];
                FastVecSub(q, g_tether_l02_nodes[k].points + j2, &g_tether_l02_headers[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l02_nodes[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l02_nodes[k].points + j2, &g_tether_l02_headers[k].points[j2 - 1], tmp[j2]);
            {
                int x = g_tether_x_offsets_l02[k];
                int y = g_tether_slot_timers_l02[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_marker_fade[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(s2B0, v60, g_tether_l02_vec_scale * 1.2f);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xC, tsize * 0.3f, tsize, g_beam_halo_color_l02 | 0x7F000000, 0, spin, s2B0, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, s2B0, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xA, tsize * 0.1f, tsize, g_beam_halo_color_l02 | 0x7F000000, 0, spin, &g_zero_vector_l02, 1, 0.0f);
    }
}
