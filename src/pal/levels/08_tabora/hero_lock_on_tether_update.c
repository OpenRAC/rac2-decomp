#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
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

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the hero tether rope each frame: picks the targets it locks onto, and moves, collides and ripples the rope points between the hero and the target. */
void hero_lock_on_tether_update_l08_pal(Moby *self)
{
    int locked = (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l08 * 0.05f;
    LockOnTetherVars *tether = self->pvars;
    float vec_0[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float rope_side[4] __attribute__((aligned(16)));
    float rope_step[4] __attribute__((aligned(16)));
    float rope_offset[4] __attribute__((aligned(16)));
    float rope_wave[4] __attribute__((aligned(16)));
    Moby *held[128];
    float scratch_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float unused_vecs[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int got, nheld;
    float best_score = 0.0f, second_score = 0.0f;
    float len;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int list_index;
    float dist, ang, aim_angle, side_dot, planar_length, score, proj, angle_score, distance_score;
    float first_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int fa2;
    Moby *ht;
    TargetInfo *hinfo;
    float *tv, apj;
    TargetInfo *ainfo;
    int cooldown_a;
    float bpj;
    TargetInfo *binfo;
    int cooldown_b;
    float ksize, kf, side_sign;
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
                                FastVecSub(vec_0, candidate->position, tether);
                                if (g_spherical_world_l08 != 0) {
                                    proj = FastVecDot(vec_0, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vb, vec_0, va);
                                    dist = FastVecLength(vb);
                                } else {
                                    dist = vec_length_xy(vec_0);
                                }
                                if (!(g_tether_reach_l08 < dist)) {
                                    ang = FastDiffRots(g_camera_l08.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l08.pos[0], candidate->position[1] - g_camera_l08.pos[1]));
                                    if (!(g_tether_rope_max_angle < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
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
                                            aim_angle = 1.5707964f - FastArcSin(side_dot / planar_length);
                                        } else {
                                            aim_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_rope_slack_a < aim_angle)) {
                                                angle_score = (g_tether_rope_max_angle - ang) / g_tether_rope_max_angle;
                                                distance_score = (g_tether_reach_l08 - dist) / g_tether_reach_l08;
                                                score = angle_score * g_tether_rope_score_scale + distance_score;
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
        if (tether->first_target != 0) {
            second = best;
        } else {
            tether->first_target = best;
            tether->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l08) != 0)
                g_tether_beam_cooldown_l08 = 8;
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
        qcopy(vec_0, target_a->position);
        FastVecScale(va, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(vec_0, vec_0, va);
        len = fast_vec_dist(tether, vec_0);
        reach = len * 0.05f;
    }
    if (tether->second_target != 0) {
        pvars_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(va, target_b->position);
        FastVecScale(vb, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(vec_0, va) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l08 = 0x207F20;
    else
        g_beam_halo_color_l08 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit1, self, 0x210000, vb, (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0x10, g_hero.moby, &hit1, 0.3f);
    FastVecSub(rope_dir, tether->end, tether);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(rope_side, rope_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, rope_side, 0.17453295f);
    }
    got = 0;
    FastVecScale(rope_offset, rope_dir, reach);
    nheld = 0;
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
        old = g_tether_chain_heights_l08[i];
        g_tether_chain_heights_l08[i] = height;
        g_tether_chain_positions_l08[0][i].f[2] = g_tether_chain_positions_l08[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l08[0][i], &g_tether_chain_positions_l08[0][i]);
        FastVecSub(rope_side, &g_tether_chain_positions_l08[0][i], g_tether_chain_steps_l08[i]);
        lerp_vector(rope_step, rope_side, rope_offset, 0.85f);
        {
            float cm = FastVecLength(rope_step);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l08[0][i - 1];
                qcopy(&g_tether_chain_positions_l08[0][i], prev);
            } else {
                FastVecScale(rope_step, rope_step, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l08[0][i], g_tether_chain_steps_l08[i], rope_step);
                qcopy(rope_offset, rope_step);
            }
        }
        g_tether_chain_positions_l08[0][i].f[2] = g_tether_chain_positions_l08[0][i].f[2] + height;
        FastVecSub(rope_side, &g_tether_chain_positions_l08[0][i], g_tether_chain_steps_l08[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(scratch_vec, vec_0, &g_tether_chain_positions_l08[0][i]);
                length = FastVecLength(scratch_vec);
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
                    FastVecScale(scratch_vec, scratch_vec, reach / length);
                    lerp_vector(rope_offset, rope_offset, scratch_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_vec, va, &g_tether_chain_positions_l08[0][i]);
                else
                    FastVecSub(scratch_vec, vec_0, &g_tether_chain_positions_l08[0][i]);
                length = FastVecLength(scratch_vec);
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
                    FastVecScale(scratch_vec, scratch_vec, reach / length);
                    lerp_vector(rope_offset, rope_offset, scratch_vec, blend);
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
                float bearing = FastAddRotations(fast_arc_tan(rope_side[0], rope_side[1]), 1.5707965f);
                {
                    float radial = g_tether_rope_radial_scale * FastCos(angle);
                    rope_wave[0] = FastCos(bearing) * radial;
                    rope_wave[1] = FastSin(bearing) * radial;
                    rope_wave[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l08[i], rope_wave);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[1][i], rope_wave);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[0][i]);
            g_tether_chain_positions_l08[1][i].f[2] = g_tether_chain_positions_l08[1][i].f[2] + g_tether_chain_mirror_heights_l08[fa2];
            FastVecAdd(&g_tether_chain_positions_l08[1][i], &g_tether_chain_positions_l08[1][i], &g_tether_chain_offsets_l08[fa2]);
            qcopy(rope_wave, &g_tether_chain_offsets_l08[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l08[0][i], g_camera_l08.pos);
            if (g_spherical_world_l08 != 0) {
                float cpj = FastVecDot(vb, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch_vec, ax, cpj);
                    FastVecSub(vb, vb, scratch_vec);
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
            got = CollLine(g_tether_rope_coll_starts[i], &g_tether_chain_positions_l08[0][i], 0x10, self, 0);
            if (got != 0) {
                ht = (Moby *)g_collision_hit_l08.moby;
                if (ht != 0) {
                    hinfo = moby_get_target_info(ht);
                    if ((float *)hinfo == 0) {
                        QueueMobyImpact(ht, &hit1);
                    } else if (ht->pclass == 0 || ht->pclass->type != 5) {
                        QueueMobyImpact(ht, &hit1);
                    } else {
                        got = 0;
                        held[nheld++] = ht;
                        ht->collision = 0;
                    }
                }
                if (got != 0) {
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
    for (n = 0; n < nheld; n++)
        held[n]->collision = held[n]->pclass->collision;
    if (got == 0)
        qcopy(tether->end, &g_tether_rope_anchor);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(scratch_vec, tether->first_target->position, g_camera_l08.pos);
        if (g_spherical_world_l08 != 0) {
            apj = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(scratch_vec, scratch_vec, tv);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, self, 0x210000, scratch_vec, (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)self->oclass;
        cooldown_a = 5;
        QueueMobyImpact(tether->first_target, &hb.a.r);
        ainfo = moby_get_target_info(tether->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                cooldown_a = 1;
        }
        {
            short result = PAL_FRAMES(cooldown_a);
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_vec, tether->second_target->position, g_camera_l08.pos);
        if (g_spherical_world_l08 != 0) {
            bpj = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(scratch_vec, scratch_vec, hb.q);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, self, 0x210000, scratch_vec, (&g_weapon_table_l08[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)self->oclass;
        cooldown_b = 5;
        QueueMobyImpact(tether->second_target, &hb.b.r);
        binfo = moby_get_target_info(tether->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                cooldown_b = 1;
        }
        {
            short result = PAL_FRAMES(cooldown_b);
            tether->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hb.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hb.q, tether->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l08[k]) != 0) {
            g_tether_slot_timers_l08[k] = PAL_FRAMES(g_tether_reset_times_l08[k]);
            g_tether_segment_fades_l08[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch_vec, rope_dir, ksize);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], angle0);
            qcopy(g_tether_rope_nodes_l08[k].points, hb.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_rope_nodes_l08[k].points[1], hb.q, scratch_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_rope_headers[k].points[j1 - 1], g_camera_l08.pos);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, hb.q + 4, kf);
                FastVecAdd(g_tether_rope_nodes_l08[k].points + j1, &g_tether_rope_headers[k].points[j1 - 1], scratch_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = unused_vecs[j2];
                FastVecSub(q, g_tether_rope_nodes_l08[k].points + j2, &g_tether_rope_headers[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_rope_nodes_l08[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_rope_nodes_l08[k].points + j2, &g_tether_rope_headers[k].points[j2 - 1], unused_vecs[j2]);
            {
                int x = g_tether_x_offsets_l08[k];
                int y = g_tether_slot_timers_l08[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_segment_fades_l08[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch_vec, rope_dir, g_tether_rope_vec_scale * 1.2f);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xC, tsize * 0.3f, tsize, g_beam_halo_color_l08 | 0x7F000000, 0, spin, scratch_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, scratch_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xA, tsize * 0.1f, tsize, g_beam_halo_color_l08 | 0x7F000000, 0, spin, &g_zero_vector_l08, 1, 0.0f);
    }
}
