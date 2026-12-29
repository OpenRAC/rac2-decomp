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

extern WeaponRow g_weapon_table_l08[];
extern int g_spherical_world_l08;
extern Vec4 g_zero_vector_l08 MACRO_ADDR;
extern int g_tether_beam_cooldown_l08;
extern short g_tether_slot_timers_l08[] MACRO_ADDR;
extern short g_tether_segment_fades_l08[] MACRO_ADDR;
extern short g_tether_reset_times_l08[] MACRO_ADDR;
extern short g_tether_x_offsets_l08[] MACRO_ADDR;
extern CameraSystem g_camera_l08;
extern CollisionHit g_collision_hit_l08;
extern Moby *g_target_list_l08[];
extern float g_tether_rope_coll_starts[][4], g_tether_chain_steps_l08[][4];
extern Vec4 g_tether_chain_positions_l08[2][20];
extern VecQuad g_tether_rope_anchor;
extern float g_tether_chain_heights_l08[];
extern Vec4 g_tether_chain_offsets_l08[];
extern float g_tether_chain_mirror_heights_l08[];
extern TetherBoltBefore g_tether_rope_headers[];
extern TetherBolt g_tether_rope_nodes_l08[];

extern float g_tether_reach_l08 __attribute__((sda));
extern float g_tether_rope_slack_a __attribute__((sda));
extern float g_tether_rope_max_angle __attribute__((sda));
extern float g_tether_rope_wave_spacing __attribute__((sda));
extern float g_tether_rope_amp_start __attribute__((sda));
extern float g_tether_rope_amp_end __attribute__((sda));
extern float g_tether_height_phase_l08 __attribute__((sda));
extern float g_tether_rope_wave_speed __attribute__((sda));
extern float g_tether_angle_phase_l08 __attribute__((sda));
extern float g_tether_rope_twist_speed __attribute__((sda));
extern float g_tether_rope_wave_step __attribute__((sda));
extern float g_tether_rope_wave_amp __attribute__((sda));
extern float g_tether_rope_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l08 __attribute__((sda));
extern float g_tether_rope_phase_speed __attribute__((sda));
extern float g_tether_rope_amp_phase_step __attribute__((sda));
extern float g_tether_rope_height_jitter_min __attribute__((sda));
extern float g_tether_rope_height_jitter_max __attribute__((sda));
extern float g_tether_rope_vec_scale __attribute__((sda));
extern float g_tether_rope_score_scale __attribute__((sda));
extern int g_beam_halo_color_l08 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether: picks up to two targets in range and in front of the player, drags
   two twenty-point strands toward them with waves and world collision, sends the targets hits,
   and draws the branching sparks and glow spots. A flag in the held item's record allows the
   second target. */
void lock_on_tether_update_l08(Moby *moby)
{
    int locked = (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l08 * 0.05f;
    LockOnTetherVars *tether = moby->pvars;
    float to_target[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float link[4] __attribute__((aligned(16)));
    float link_step[4] __attribute__((aligned(16)));
    float wave_offset[4] __attribute__((aligned(16)));
    Moby *passed_mobys[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int blocked, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int list_index;
    float dist, heading_difference, aim_angle, side_dot, planar_length, score, proj, angle_score, distance_score;
    float first_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, cd;
    int fa2;
    Moby *ht;
    TargetInfo *hinfo;
    float *tv, axis_dot_a;
    TargetInfo *ainfo;
    int cooldown_a;
    float axis_dot_b;
    TargetInfo *binfo;
    int cooldown_b;
    float branch_length, kf, side_sign;
    int j1, j2;
    float *jitter;
    int spin;
    float spot_size, cd2;
    Vec4 *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l08 = FastAddRotations(g_tether_height_phase_l08, g_tether_rope_wave_speed);
    g_tether_angle_phase_l08 = fast_subtract_rotations(g_tether_angle_phase_l08, g_tether_rope_twist_speed);
    g_tether_wave_phase_l08 = FastAddRotations(g_tether_wave_phase_l08, g_tether_rope_phase_speed);

    if (tether->first_target == 0 || (locked && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            list_index = 0;
            for (candidate = g_target_list_l08[0]; candidate != 0; candidate = g_target_list_l08[++list_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(to_target, candidate->position, tether);
                                if (g_spherical_world_l08 != 0) {
                                    proj = FastVecDot(to_target, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vb, to_target, va);
                                    dist = FastVecLength(vb);
                                } else {
                                    dist = vec_length_xy(to_target);
                                }
                                if (!(g_tether_reach_l08 < dist)) {
                                    heading_difference = FastDiffRots(g_camera_l08.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l08.pos[0], candidate->position[1] - g_camera_l08.pos[1]));
                                    if (!(g_tether_rope_max_angle < heading_difference)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        aim_angle = 0.0f;
                                        if (g_spherical_world_l08 != 0) {
                                            FastVecSub(va, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(va, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(va, va, vb);
                                            side_dot = FastVecDot(va, g_hero.moby->rot_rows);
                                            planar_length = FastVecLength(va);
                                            if (planar_length == 0.0f)
                                                continue;
                                            aim_angle = (PI / 2) - FastArcSin(side_dot / planar_length);
                                        } else {
                                            aim_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_rope_slack_a < aim_angle)) {
                                                angle_score = (g_tether_rope_max_angle - heading_difference) / g_tether_rope_max_angle;
                                                distance_score = (g_tether_reach_l08 - dist) / g_tether_reach_l08;
                                                score = angle_score * g_tether_rope_score_scale + distance_score;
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
        if (tether->first_target != 0) {
            second = best;
        } else {
            tether->first_target = best;
            tether->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l08) != 0)
                g_tether_beam_cooldown_l08 = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(tether, best->position);
        if (first_distance < g_tether_reach_l08 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l08) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    len = 0.0f;
    if (tether->first_target != 0) {
        pvars_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(to_target, target_a->position);
        FastVecScale(va, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(to_target, to_target, va);
        len = fast_vec_dist(tether, to_target);
        reach = len * 0.05f;
    }
    if (tether->second_target != 0) {
        pvars_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(va, target_b->position);
        FastVecScale(vb, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(to_target, va) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l08 = 0x207F20;
    else
        g_beam_halo_color_l08 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit1, moby, 0x210000, vb, (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)moby->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &hit1);
    FastVecSub(rope_dir, tether->end, tether);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(link_offset, rope_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, link_offset, DEG(10));
    }
    blocked = 0;
    FastVecScale(link_step, rope_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l08[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l08[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_rope_amp_start + (g_tether_rope_amp_end - g_tether_rope_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l08 + (float)i * g_tether_rope_wave_spacing));
        height += math_random_signed_float_range(g_tether_rope_height_jitter_min, g_tether_rope_height_jitter_max);
        old_height = g_tether_chain_heights_l08[i];
        g_tether_chain_heights_l08[i] = height;
        g_tether_chain_positions_l08[0][i].f[2] = g_tether_chain_positions_l08[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l08[0][i], &g_tether_chain_positions_l08[0][i]);
        FastVecSub(link_offset, &g_tether_chain_positions_l08[0][i], g_tether_chain_steps_l08[i]);
        lerp_vector(link, link_offset, link_step, 0.85f);
        {
            float cm = FastVecLength(link);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l08[0][i - 1];
                qcopy(&g_tether_chain_positions_l08[0][i], prev);
            } else {
                FastVecScale(link, link, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l08[0][i], g_tether_chain_steps_l08[i], link);
                qcopy(link_step, link);
            }
        }
        g_tether_chain_positions_l08[0][i].f[2] = g_tether_chain_positions_l08[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_chain_positions_l08[0][i], g_tether_chain_steps_l08[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(s2B0, to_target, &g_tether_chain_positions_l08[0][i]);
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
                    lerp_vector(link_step, link_step, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, va, &g_tether_chain_positions_l08[0][i]);
                else
                    FastVecSub(s2B0, to_target, &g_tether_chain_positions_l08[0][i]);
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
                    lerp_vector(link_step, link_step, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l08 + (float)i * g_tether_rope_wave_step);
            amp = g_tether_rope_wave_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l08 + (float)i * g_tether_rope_amp_phase_step));
            qcopy(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l08[i] = height;
            g_tether_chain_positions_l08[1][i].f[2] = g_tether_chain_positions_l08[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(link_offset[0], link_offset[1]), DEG(90));
                {
                    float radial = g_tether_rope_radial_scale * FastCos(angle);
                    wave_offset[0] = FastCos(bearing) * radial;
                    wave_offset[1] = FastSin(bearing) * radial;
                    wave_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l08[i], wave_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[1][i], wave_offset);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[0][i]);
            g_tether_chain_positions_l08[1][i].f[2] = g_tether_chain_positions_l08[1][i].f[2] + g_tether_chain_mirror_heights_l08[fa2];
            FastVecAdd(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[1][i], &g_tether_chain_offsets_l08[fa2]);
            qcopy(wave_offset, &g_tether_chain_offsets_l08[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l08[0][i], g_camera_l08.pos);
            if (g_spherical_world_l08 != 0) {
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
            blocked = CollLine(g_tether_rope_coll_starts[i], &g_tether_chain_positions_l08[0][i], 0x10, moby, 0);
            if (blocked != 0) {
                ht = (Moby *)g_collision_hit_l08.moby;
                if (ht != 0) {
                    hinfo = moby_get_target_info(ht);
                    if ((float *)hinfo == 0) {
                        QueueMobyImpact(ht, &hit1);
                    } else if (ht->pclass == 0 || ht->pclass->type != 5) {
                        QueueMobyImpact(ht, &hit1);
                    } else {
                        blocked = 0;
                        passed_mobys[passed_count++] = ht;
                        ht->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_chain_positions_l08[0][i], g_collision_hit_l08.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l08.point.f);
                    if ((Moby *)g_collision_hit_l08.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Give back the collision of the targets the rope was allowed to pass through. */
    for (n = 0; n < passed_count; n++)
        passed_mobys[n]->collision = passed_mobys[n]->pclass->collision;
    if (blocked == 0)
        qcopy(tether->end, &g_tether_rope_anchor);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, tether->first_target->position, g_camera_l08.pos);
        if (g_spherical_world_l08 != 0) {
            axis_dot_a = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], axis_dot_a);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, moby, 0x210000, s2B0, (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)moby->oclass;
        cooldown_a = 5;
        QueueMobyImpact(tether->first_target, &hb.a.r);
        ainfo = moby_get_target_info(tether->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                cooldown_a = 1;
        }
        {
            short result = cooldown_a;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, tether->second_target->position, g_camera_l08.pos);
        if (g_spherical_world_l08 != 0) {
            axis_dot_b = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], axis_dot_b);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, moby, 0x210000, s2B0, (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)moby->oclass;
        cooldown_b = 5;
        QueueMobyImpact(tether->second_target, &hb.b.r);
        binfo = moby_get_target_info(tether->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                cooldown_b = 1;
        }
        {
            short result = cooldown_b;
            tether->u.s.unk_46 = result;
        }
    }
    /* Four spark branches: two from the start of the rope and two from its end. Each is rebuilt
       when its timer runs out and jittered otherwise. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hb.q, from);
            }
            branch_length = 0.4f;
        } else {
            qcopy(hb.q, tether->end);
            branch_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l08[k]) != 0) {
            g_tether_slot_timers_l08[k] = g_tether_reset_times_l08[k];
            g_tether_segment_fades_l08[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(s2B0, rope_dir, branch_length);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
            qcopy(g_tether_rope_nodes_l08[k].points, hb.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_rope_nodes_l08[k].points[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_rope_headers[k].points[j1 - 1], g_camera_l08.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_rope_nodes_l08[k].points + j1, &g_tether_rope_headers[k].points[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter = tmp[j2];
                FastVecSub(jitter, g_tether_rope_nodes_l08[k].points + j2, &g_tether_rope_headers[k].points[j2 - 1]);
                jitter[0] = jitter[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[1] = jitter[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[2] = jitter[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_rope_nodes_l08[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_rope_nodes_l08[k].points + j2, &g_tether_rope_headers[k].points[j2 - 1], tmp[j2]);
            {
                int x = g_tether_x_offsets_l08[k];
                int y = g_tether_slot_timers_l08[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_segment_fades_l08[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(s2B0, rope_dir, g_tether_rope_vec_scale);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spot_size * 0.3f, spot_size, g_beam_halo_color_l08 | 0x7F000000, 0, spin, s2B0, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spot_size * 0.15f, spot_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spot_size * 0.1f, spot_size, g_beam_halo_color_l08 | 0x7F000000, 0, spin, &g_zero_vector_l08, 0.0f, 1);
    }
}
