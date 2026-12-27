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

extern WeaponRow g_weapon_table_l11[];
extern int g_spherical_world_l11;
extern Vec4 g_zero_vector_l11 MACRO_ADDR;
extern int g_tether_beam_cooldown_l11;
extern short g_tether_slot_timers_l11[] MACRO_ADDR;
extern short g_tether_label_fade[] MACRO_ADDR;
extern short g_tether_reset_times_l11[] MACRO_ADDR;
extern short g_tether_x_offsets_l11[] MACRO_ADDR;
extern CameraSystem g_camera_l11;
extern CollisionHit g_collision_hit_l11;
extern Moby *g_target_list_l11[];
extern float g_tether_l11_segment_starts[][4], g_tether_chain_steps_l11[][4];
extern Vec4 g_tether_chain_positions_l11[2][20];
extern VecQuad g_tether_l11_anchor_vec;
extern float g_tether_chain_heights_l11[];
extern Vec4 g_tether_chain_offsets_l11[];
extern float g_tether_chain_mirror_heights_l11[];
extern TetherBoltBefore g_tether_l11_rope_points[];
extern TetherBolt g_tether_l11_rope_nodes[];

extern float g_tether_reach_l11 __attribute__((sda));
extern float g_tether_l11_side_limit __attribute__((sda));
extern float g_tether_l11_angle_limit __attribute__((sda));
extern float g_tether_l11_wave_a_step __attribute__((sda));
extern float g_tether_wave_a_amp_start __attribute__((sda));
extern float g_tether_wave_a_amp_end __attribute__((sda));
extern float g_tether_height_phase_l11 __attribute__((sda));
extern float g_tether_l11_wave_a_speed __attribute__((sda));
extern float g_tether_angle_phase_l11 __attribute__((sda));
extern float g_tether_l11_wave_b_speed __attribute__((sda));
extern float g_tether_l11_wave_b_step __attribute__((sda));
extern float g_tether_l11_wave_c_amp __attribute__((sda));
extern float g_tether_l11_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l11 __attribute__((sda));
extern float g_tether_l11_wave_c_speed __attribute__((sda));
extern float g_tether_l11_wave_c_step __attribute__((sda));
extern float g_tether_l11_noise_min __attribute__((sda));
extern float g_tether_l11_noise_max __attribute__((sda));
extern float g_tether_chain_scale __attribute__((sda));
extern float g_tether_l11_angle_weight __attribute__((sda));
extern int g_beam_halo_color_l11 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the lock-on tether (PAL): picks up to two targets, bends a chain of twenty points
   from the hero's hand toward them, and spawns the glow spots and sparks along it. */
void gadget_l11_update_lock_on_tether_pal(Moby *self)
{
    int locked = (&g_weapon_table_l11[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l11 * 0.05f;
    LockOnTetherVars *st = self->pvars;
    float end_a[4] __attribute__((aligned(16)));
    float vec_a[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float chain_dir[4] __attribute__((aligned(16)));
    float seg_offset[4] __attribute__((aligned(16)));
    float seg_blend[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float spark_offset[4] __attribute__((aligned(16)));
    Moby *held[128];
    float scratch_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int got, nheld;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int n;
    Moby *t;
    int sn;
    float dist, ang, side_angle, cs, sm, score, proj, fa, fb;
    float dist_best;
    TargetInfo *info_a;
    TargetInfo *info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, divisor;
    int mirror_index;
    Moby *ht;
    TargetInfo *hinfo;
    float *tv, proj_a;
    TargetInfo *ainfo;
    int frames_a;
    float proj_b;
    TargetInfo *binfo;
    int frames_b;
    float ksize, kink, kink_sign;
    int j1, j2;
    float *q;
    int spin;
    float tsize, divisor_b;
    Vec4 *prev;
    float side_proj, normal_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l11 = FastAddRotations(g_tether_height_phase_l11, g_tether_l11_wave_a_speed);
    g_tether_angle_phase_l11 = fast_subtract_rotations(g_tether_angle_phase_l11, g_tether_l11_wave_b_speed);
    g_tether_wave_phase_l11 = FastAddRotations(g_tether_wave_phase_l11, g_tether_l11_wave_c_speed);

    if (st->first_target == 0 || (locked && st->second_target == 0)) {
        if (st->second_target != 0) {
            st->first_target = st->second_target;
            st->u.s.first_frames = st->u.s.second_frames;
            st->second_target = 0;
            st->u.s.second_frames = 0;
        } else {
            sn = 0;
            for (t = g_target_list_l11[0]; t != 0; t = g_target_list_l11[++sn]) {
                if (t != st->first_target && t != st->second_target) {
                    if (t != 0 && t->pclass != 0 && t->pclass->type == 5) {
                        if (t->state != MOBY_FREE) {
                        if (t->state != MOBY_DELETED) {
                            if (moby_get_target_info(t) != 0) {
                                FastVecSub(end_a, t->position, st);
                                if (g_spherical_world_l11 != 0) {
                                    proj = FastVecDot(end_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(vec_a, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vec_b, end_a, vec_a);
                                    dist = FastVecLength(vec_b);
                                } else {
                                    dist = vec_length_xy(end_a);
                                }
                                if (!(g_tether_reach_l11 < dist)) {
                                    ang = FastDiffRots(g_camera_l11.rot[2], fast_arc_tan(t->position[0] - g_camera_l11.pos[0], t->position[1] - g_camera_l11.pos[1]));
                                    if (!(g_tether_l11_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l11 != 0) {
                                            FastVecSub(vec_a, t->position, g_hero.motion.pos);
                                            side_proj = FastVecDot(vec_a, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vec_b, g_hero.moby->rot_rows[2], side_proj);
                                            FastVecSub(vec_a, vec_a, vec_b);
                                            cs = FastVecDot(vec_a, g_hero.moby->rot_rows);
                                            sm = FastVecLength(vec_a);
                                            if (sm == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(cs / sm);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(t->position[0] - g_hero.motion.pos[0], t->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_l11_side_limit < side_angle)) {
                                                fa = (g_tether_l11_angle_limit - ang) / g_tether_l11_angle_limit;
                                                fb = (g_tether_reach_l11 - dist) / g_tether_reach_l11;
                                                score = fa * g_tether_l11_angle_weight + fb;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second = best;
                                                    best = t;
                                                } else if (secondScore < score) {
                                                    second = t;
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
        if (st->first_target != 0) {
            second = best;
        } else {
            st->first_target = best;
            st->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l11) != 0)
                g_tether_beam_cooldown_l11 = 8;
        }
    }
    if (second != 0 && locked) {
        dist_best = fast_vec_dist(st, best->position);
        if (dist_best < g_tether_reach_l11 && dist_best + fast_vec_dist(best->position, second->position) < g_tether_reach_l11) {
            st->u.s.second_frames = 0;
            st->second_target = second;
        }
    }
    len = 0.0f;
    if (st->first_target != 0) {
        info_a = moby_get_target_info(st->first_target);
        target_a = st->first_target;
        qcopy(end_a, target_a->position);
        FastVecScale(vec_a, target_a->rot_rows[2], info_a->aim_height);
        FastVecAdd(end_a, end_a, vec_a);
        len = fast_vec_dist(st, end_a);
        reach = len * 0.05f;
    }
    if (st->second_target != 0) {
        info_b = moby_get_target_info(st->second_target);
        target_b = st->second_target;
        qcopy(vec_a, target_b->position);
        FastVecScale(vec_b, target_b->rot_rows[2], info_b->aim_height);
        FastVecAdd(vec_a, vec_a, vec_b);
        reach = (fast_vec_dist(end_a, vec_a) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l11 = 0x207F20;
    else
        g_beam_halo_color_l11 = 0x7F2020;
    vec_clear_128(vec_b);
    make_hit_descriptor(&hit1, self, 0x210000, vec_b, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    st->point_count = 0x14;
    coll_process_hit(st, 0x10, g_hero.moby, &hit1, 0.3f);
    FastVecSub(chain_dir, st->end, st);
    vec_scale_to_length(chain_dir, chain_dir, 1.0f);
    if (st->first_target != 0 || st->second_target != 0) {
        FastVecCross(seg_offset, chain_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(chain_dir, chain_dir, seg_offset, DEG(10));
    }
    got = 0;
    FastVecScale(pull, chain_dir, reach);
    nheld = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = st->start;
        qcopy(g_tether_chain_positions_l11[0], anchor);
    }
    {
        float *anchor = st->start;
        qcopy(g_tether_chain_positions_l11[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_wave_a_amp_start + (g_tether_wave_a_amp_end - g_tether_wave_a_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l11 + (float)i * g_tether_l11_wave_a_step));
        height += math_random_signed_float_range(g_tether_l11_noise_min, g_tether_l11_noise_max);
        old = g_tether_chain_heights_l11[i];
        g_tether_chain_heights_l11[i] = height;
        g_tether_chain_positions_l11[0][i].f[2] = g_tether_chain_positions_l11[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l11[0][i], &g_tether_chain_positions_l11[0][i]);
        FastVecSub(seg_offset, &g_tether_chain_positions_l11[0][i], g_tether_chain_steps_l11[i]);
        lerp_vector(seg_blend, seg_offset, pull, 0.85f);
        {
            float cm = FastVecLength(seg_blend);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l11[0][i - 1];
                qcopy(&g_tether_chain_positions_l11[0][i], prev);
            } else {
                FastVecScale(seg_blend, seg_blend, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l11[0][i], g_tether_chain_steps_l11[i], seg_blend);
                qcopy(pull, seg_blend);
            }
        }
        g_tether_chain_positions_l11[0][i].f[2] = g_tether_chain_positions_l11[0][i].f[2] + height;
        FastVecSub(seg_offset, &g_tether_chain_positions_l11[0][i], g_tether_chain_steps_l11[i]);
        if (st->first_target != 0) {
            if (!locked || st->second_target == 0) {
                FastVecSub(scratch_vec, end_a, &g_tether_chain_positions_l11[0][i]);
                length = FastVecLength(scratch_vec);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        divisor = IntToFloat(0x13 - i);
                        reach = length / divisor;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch_vec, scratch_vec, reach / length);
                    lerp_vector(pull, pull, scratch_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_vec, vec_a, &g_tether_chain_positions_l11[0][i]);
                else
                    FastVecSub(scratch_vec, end_a, &g_tether_chain_positions_l11[0][i]);
                length = FastVecLength(scratch_vec);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        divisor = IntToFloat(9 - i);
                        reach = length / divisor;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        divisor_b = IntToFloat(0x13 - i);
                        reach = length / divisor_b;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch_vec, scratch_vec, reach / length);
                    lerp_vector(pull, pull, scratch_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l11 + (float)i * g_tether_l11_wave_b_step);
            amp = g_tether_l11_wave_c_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l11 + (float)i * g_tether_l11_wave_c_step));
            qcopy(&g_tether_chain_positions_l11[1][i], &g_tether_chain_positions_l11[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l11[i] = height;
            g_tether_chain_positions_l11[1][i].f[2] = g_tether_chain_positions_l11[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(seg_offset[0], seg_offset[1]), DEG(90));
                {
                    float radial = g_tether_l11_radial_scale * FastCos(angle);
                    spark_offset[0] = FastCos(bearing) * radial;
                    spark_offset[1] = FastSin(bearing) * radial;
                    spark_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l11[i], spark_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l11[1][i], &g_tether_chain_positions_l11[1][i], spark_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l11[1][i], &g_tether_chain_positions_l11[0][i]);
            g_tether_chain_positions_l11[1][i].f[2] = g_tether_chain_positions_l11[1][i].f[2] + g_tether_chain_mirror_heights_l11[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l11[1][i], &g_tether_chain_positions_l11[1][i], &g_tether_chain_offsets_l11[mirror_index]);
            qcopy(spark_offset, &g_tether_chain_offsets_l11[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vec_b, &g_tether_chain_positions_l11[0][i], g_camera_l11.pos);
            if (g_spherical_world_l11 != 0) {
                float cpj = FastVecDot(vec_b, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch_vec, ax, cpj);
                    FastVecSub(vec_b, vec_b, scratch_vec);
                }
            } else {
                vec_b[2] = 0;
            }
            normal_length = FastVecLength(vec_b);
            if (normal_length == 0.0f)
                vec_b[2] = 1.0f;
            else
                FastVecScale(vec_b, vec_b, 1.0f / normal_length);
            vec_b[3] = HIT_PUSH_MARK;
            qcopy(&hit1, vec_b);
            got = CollLine(g_tether_l11_segment_starts[i], &g_tether_chain_positions_l11[0][i], 0x10, self, 0);
            if (got != 0) {
                ht = (Moby *)g_collision_hit_l11.moby;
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
                    qcopy(&g_tether_chain_positions_l11[0][i], g_collision_hit_l11.point.f);
                    {
                        short last = i;
                        st->point_count = last;
                    }
                    qcopy(st->end, g_collision_hit_l11.point.f);
                    if ((Moby *)g_collision_hit_l11.moby == 0) {
                        st->first_target = 0;
                        st->u.s.first_frames = 0;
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
        qcopy(st->end, &g_tether_l11_anchor_vec);
    if (st->first_target != 0 && (st->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(scratch_vec, st->first_target->position, g_camera_l11.pos);
        if (g_spherical_world_l11 != 0) {
            proj_a = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], proj_a);
            FastVecSub(scratch_vec, scratch_vec, tv);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, self, 0x210000, scratch_vec, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)self->oclass;
        frames_a = 5;
        QueueMobyImpact(st->first_target, &hb.a.r);
        ainfo = moby_get_target_info(st->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                frames_a = 1;
        }
        {
            short result = PAL_FRAMES(frames_a);
            st->u.s.unk_44 = result;
        }
    }
    if (st->second_target != 0 && (st->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_vec, st->second_target->position, g_camera_l11.pos);
        if (g_spherical_world_l11 != 0) {
            proj_b = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], proj_b);
            FastVecSub(scratch_vec, scratch_vec, hb.q);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, self, 0x210000, scratch_vec, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)self->oclass;
        frames_b = 5;
        QueueMobyImpact(st->second_target, &hb.b.r);
        binfo = moby_get_target_info(st->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                frames_b = 1;
        }
        {
            short result = PAL_FRAMES(frames_b);
            st->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = st->start;
                qcopy(hb.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hb.q, st->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l11[k]) != 0) {
            g_tether_slot_timers_l11[k] = PAL_FRAMES(g_tether_reset_times_l11[k]);
            g_tether_label_fade[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch_vec, chain_dir, ksize);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], angle0);
            qcopy(g_tether_l11_rope_nodes[k].points, hb.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_l11_rope_nodes[k].points[1], hb.q, scratch_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_l11_rope_points[k].points[j1 - 1], g_camera_l11.pos);
                kink = math_random_float_range(DEG(10), DEG(55)) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, hb.q + 4, kink);
                FastVecAdd(g_tether_l11_rope_nodes[k].points + j1, &g_tether_l11_rope_points[k].points[j1 - 1], scratch_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = tmp[j2];
                FastVecSub(q, g_tether_l11_rope_nodes[k].points + j2, &g_tether_l11_rope_points[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l11_rope_nodes[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l11_rope_nodes[k].points + j2, &g_tether_l11_rope_points[k].points[j2 - 1], tmp[j2]);
            {
                int x = g_tether_x_offsets_l11[k];
                int y = g_tether_slot_timers_l11[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kink = IntToFloat(x);
                kink = kink / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kink) * 32.0f);
                g_tether_label_fade[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch_vec, chain_dir, g_tether_chain_scale * 1.2f);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(st, 0xC, tsize * 0.3f, tsize, g_beam_halo_color_l11 | 0x7F000000, 0, spin, scratch_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(st, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, scratch_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(st->end, 0xA, tsize * 0.1f, tsize, g_beam_halo_color_l11 | 0x7F000000, 0, spin, &g_zero_vector_l11, 1, 0.0f);
    }
}
