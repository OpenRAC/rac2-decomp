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

extern WeaponRow g_weapon_table_l05[];
extern int g_spherical_world_l05;
extern Vec4 g_zero_vector_l05 MACRO_ADDR;
extern int g_tether_beam_cooldown_l05;
extern short g_tether_slot_timers_l05[] MACRO_ADDR;
extern short g_lock_on_reticle_fades[] MACRO_ADDR;
extern short g_tether_reset_times_l05[] MACRO_ADDR;
extern short g_tether_x_offsets_l05[] MACRO_ADDR;
extern CameraSystem g_camera_l05;
extern CollisionHit g_collision_hit_l05;
extern Moby *g_target_list_l05[];
extern float g_tether_l05_segment_starts[][4], g_tether_chain_steps_l05[][4];
extern Vec4 g_tether_chain_positions_l05[2][20];
extern VecQuad g_tether_l05_end_point;
extern float g_tether_chain_heights_l05[];
extern Vec4 g_tether_chain_offsets_l05[];
extern float g_tether_chain_mirror_heights_l05[];
extern TetherBoltBefore g_tether_bolt_headers[];
extern TetherBolt g_tether_bolt_nodes[];

extern float g_tether_reach_l05 __attribute__((sda));
extern float g_tether_min_angle_cos __attribute__((sda));
extern float g_tether_l05_max_angle __attribute__((sda));
extern float g_tether_l05_wave_a_step __attribute__((sda));
extern float g_tether_l05_amp_start __attribute__((sda));
extern float g_tether_l05_amp_end __attribute__((sda));
extern float g_tether_height_phase_l05 __attribute__((sda));
extern float g_tether_l05_wave_a_speed __attribute__((sda));
extern float g_tether_angle_phase_l05 __attribute__((sda));
extern float g_tether_l05_wave_b_speed __attribute__((sda));
extern float g_tether_l05_wave_b_step __attribute__((sda));
extern float g_tether_l05_wave_c_amp __attribute__((sda));
extern float g_tether_l05_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l05 __attribute__((sda));
extern float g_tether_l05_wave_c_speed __attribute__((sda));
extern float g_tether_l05_wave_c_step __attribute__((sda));
extern float g_tether_l05_height_jitter_min __attribute__((sda));
extern float g_tether_l05_height_jitter_max __attribute__((sda));
extern float g_tether_l05_direction_scale __attribute__((sda));
extern float g_tether_l05_score_weight __attribute__((sda));
extern int g_beam_halo_color_l05 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the lock-on tether chain. It picks up to two targets in front of the player, hangs a wobbling 20-point chain from the hand to them, checks it for hits, and adds glow spots and sparks along it (PAL: 50 Hz timings). */
void tether_l05_update_lock_on_pal(Moby *self)
{
    int locked = (&g_weapon_table_l05[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l05 * 0.05f;
    LockOnTetherVars *tether = self->pvars;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float point_c[4] __attribute__((aligned(16)));
    HitInfo hit_record __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Moby *held[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int got, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int scan_index;
    float dist, ang, sa2, cs, sm, score, proj, fa, fb;
    float d0;
    TargetInfo *info_a;
    TargetInfo *info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int fa2;
    Moby *ht;
    TargetInfo *hinfo;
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

    g_tether_height_phase_l05 = FastAddRotations(g_tether_height_phase_l05, g_tether_l05_wave_a_speed);
    g_tether_angle_phase_l05 = fast_subtract_rotations(g_tether_angle_phase_l05, g_tether_l05_wave_b_speed);
    g_tether_wave_phase_l05 = FastAddRotations(g_tether_wave_phase_l05, g_tether_l05_wave_c_speed);

    if (tether->first_target == 0 || (locked && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            scan_index = 0;
            for (candidate = g_target_list_l05[0]; candidate != 0; candidate = g_target_list_l05[++scan_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(point_a, candidate->position, tether);
                                if (g_spherical_world_l05 != 0) {
                                    proj = FastVecDot(point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(point_b, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(point_c, point_a, point_b);
                                    dist = FastVecLength(point_c);
                                } else {
                                    dist = vec_length_xy(point_a);
                                }
                                if (!(g_tether_reach_l05 < dist)) {
                                    ang = FastDiffRots(g_camera_l05.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l05.pos[0], candidate->position[1] - g_camera_l05.pos[1]));
                                    if (!(g_tether_l05_max_angle < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        sa2 = 0.0f;
                                        if (g_spherical_world_l05 != 0) {
                                            FastVecSub(point_b, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(point_c, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(point_b, point_b, point_c);
                                            cs = FastVecDot(point_b, g_hero.moby->rot_rows);
                                            sm = FastVecLength(point_b);
                                            if (sm == 0.0f)
                                                continue;
                                            sa2 = (PI / 2) - FastArcSin(cs / sm);
                                        } else {
                                            sa2 = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_min_angle_cos < sa2)) {
                                                fa = (g_tether_l05_max_angle - ang) / g_tether_l05_max_angle;
                                                fb = (g_tether_reach_l05 - dist) / g_tether_reach_l05;
                                                score = fa * g_tether_l05_score_weight + fb;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l05) != 0)
                g_tether_beam_cooldown_l05 = 8;
        }
    }
    if (second != 0 && locked) {
        d0 = fast_vec_dist(tether, best->position);
        if (d0 < g_tether_reach_l05 && d0 + fast_vec_dist(best->position, second->position) < g_tether_reach_l05) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    len = 0.0f;
    if (tether->first_target != 0) {
        info_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(point_a, target_a->position);
        FastVecScale(point_b, target_a->rot_rows[2], info_a->aim_height);
        FastVecAdd(point_a, point_a, point_b);
        len = fast_vec_dist(tether, point_a);
        reach = len * 0.05f;
    }
    if (tether->second_target != 0) {
        info_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(point_b, target_b->position);
        FastVecScale(point_c, target_b->rot_rows[2], info_b->aim_height);
        FastVecAdd(point_b, point_b, point_c);
        reach = (fast_vec_dist(point_a, point_b) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l05 = 0x207F20;
    else
        g_beam_halo_color_l05 = 0x7F2020;
    vec_clear_128(point_c);
    make_hit_descriptor(&hit_record, self, 0x210000, point_c, (&g_weapon_table_l05[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit_record.kind = 5;
    hit_record.strength = 1;
    hit_record.source_class = (unsigned short)self->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0x10, g_hero.moby, &hit_record, 0.3f);
    FastVecSub(direction, tether->end, tether);
    vec_scale_to_length(direction, direction, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(offset, direction, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(direction, direction, offset, DEG(10));
    }
    got = 0;
    FastVecScale(pull, direction, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l05[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l05[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l05_amp_start + (g_tether_l05_amp_end - g_tether_l05_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l05 + (float)i * g_tether_l05_wave_a_step));
        height += math_random_signed_float_range(g_tether_l05_height_jitter_min, g_tether_l05_height_jitter_max);
        old = g_tether_chain_heights_l05[i];
        g_tether_chain_heights_l05[i] = height;
        g_tether_chain_positions_l05[0][i].f[2] = g_tether_chain_positions_l05[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l05[0][i], &g_tether_chain_positions_l05[0][i]);
        FastVecSub(offset, &g_tether_chain_positions_l05[0][i], g_tether_chain_steps_l05[i]);
        lerp_vector(step, offset, pull, 0.85f);
        {
            float cm = FastVecLength(step);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l05[0][i - 1];
                qcopy(&g_tether_chain_positions_l05[0][i], prev);
            } else {
                FastVecScale(step, step, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l05[0][i], g_tether_chain_steps_l05[i], step);
                qcopy(pull, step);
            }
        }
        g_tether_chain_positions_l05[0][i].f[2] = g_tether_chain_positions_l05[0][i].f[2] + height;
        FastVecSub(offset, &g_tether_chain_positions_l05[0][i], g_tether_chain_steps_l05[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(scratch, point_a, &g_tether_chain_positions_l05[0][i]);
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
                    lerp_vector(pull, pull, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, point_b, &g_tether_chain_positions_l05[0][i]);
                else
                    FastVecSub(scratch, point_a, &g_tether_chain_positions_l05[0][i]);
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
                    lerp_vector(pull, pull, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l05 + (float)i * g_tether_l05_wave_b_step);
            amp = g_tether_l05_wave_c_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l05 + (float)i * g_tether_l05_wave_c_step));
            qcopy(&g_tether_chain_positions_l05[1][i], &g_tether_chain_positions_l05[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l05[i] = height;
            g_tether_chain_positions_l05[1][i].f[2] = g_tether_chain_positions_l05[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(offset[0], offset[1]), DEG(90));
                {
                    float radial = g_tether_l05_radial_scale * FastCos(angle);
                    side_shift[0] = FastCos(bearing) * radial;
                    side_shift[1] = FastSin(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l05[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l05[1][i], &g_tether_chain_positions_l05[1][i], side_shift);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l05[1][i], &g_tether_chain_positions_l05[0][i]);
            g_tether_chain_positions_l05[1][i].f[2] = g_tether_chain_positions_l05[1][i].f[2] + g_tether_chain_mirror_heights_l05[fa2];
            FastVecAdd(&g_tether_chain_positions_l05[1][i], &g_tether_chain_positions_l05[1][i], &g_tether_chain_offsets_l05[fa2]);
            qcopy(side_shift, &g_tether_chain_offsets_l05[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(point_c, &g_tether_chain_positions_l05[0][i], g_camera_l05.pos);
            if (g_spherical_world_l05 != 0) {
                float cpj = FastVecDot(point_c, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(point_c, point_c, scratch);
                }
            } else {
                point_c[2] = 0;
            }
            cm2 = FastVecLength(point_c);
            if (cm2 == 0.0f)
                point_c[2] = 1.0f;
            else
                FastVecScale(point_c, point_c, 1.0f / cm2);
            point_c[3] = HIT_PUSH_MARK;
            qcopy(&hit_record, point_c);
            got = CollLine(g_tether_l05_segment_starts[i], &g_tether_chain_positions_l05[0][i], 0x10, self, 0);
            if (got != 0) {
                ht = (Moby *)g_collision_hit_l05.moby;
                if (ht != 0) {
                    hinfo = moby_get_target_info(ht);
                    if ((float *)hinfo == 0) {
                        QueueMobyImpact(ht, &hit_record);
                    } else if (ht->pclass == 0 || ht->pclass->type != 5) {
                        QueueMobyImpact(ht, &hit_record);
                    } else {
                        got = 0;
                        held[held_count++] = ht;
                        ht->collision = 0;
                    }
                }
                if (got != 0) {
                    qcopy(&g_tether_chain_positions_l05[0][i], g_collision_hit_l05.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l05.point.f);
                    if ((Moby *)g_collision_hit_l05.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < held_count; n++)
        held[n]->collision = held[n]->pclass->collision;
    if (got == 0)
        qcopy(tether->end, &g_tether_l05_end_point);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hit_buf.q;
        FastVecSub(scratch, tether->first_target->position, g_camera_l05.pos);
        if (g_spherical_world_l05 != 0) {
            apj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(scratch, scratch, tv);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_weapon_table_l05[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        an = 5;
        QueueMobyImpact(tether->first_target, &hit_buf.a.r);
        ainfo = moby_get_target_info(tether->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                an = 1;
        }
        {
            short result = PAL_FRAMES(an);
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->second_target->position, g_camera_l05.pos);
        if (g_spherical_world_l05 != 0) {
            bpj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_weapon_table_l05[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        bn = 5;
        QueueMobyImpact(tether->second_target, &hit_buf.b.r);
        binfo = moby_get_target_info(tether->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                bn = 1;
        }
        {
            short result = PAL_FRAMES(bn);
            tether->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_buf.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l05[k]) != 0) {
            g_tether_slot_timers_l05[k] = PAL_FRAMES(g_tether_reset_times_l05[k]);
            g_lock_on_reticle_fades[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, direction, ksize);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
            qcopy(g_tether_bolt_nodes[k].points, hit_buf.q);
            ks = 1.0f;
            FastVecAdd(&g_tether_bolt_nodes[k].points[1], hit_buf.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_bolt_headers[k].points[j1 - 1], g_camera_l05.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * ks;
                ks = -ks;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_bolt_nodes[k].points + j1, &g_tether_bolt_headers[k].points[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = jitter[j2];
                FastVecSub(q, g_tether_bolt_nodes[k].points + j2, &g_tether_bolt_headers[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_bolt_nodes[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_bolt_nodes[k].points + j2, &g_tether_bolt_headers[k].points[j2 - 1], jitter[j2]);
            {
                int x = g_tether_x_offsets_l05[k];
                int y = g_tether_slot_timers_l05[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_lock_on_reticle_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, direction, g_tether_l05_direction_scale * 1.2f);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xC, tsize * 0.3f, tsize, g_beam_halo_color_l05 | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xA, tsize * 0.1f, tsize, g_beam_halo_color_l05 | 0x7F000000, 0, spin, &g_zero_vector_l05, 1, 0.0f);
    }
}
