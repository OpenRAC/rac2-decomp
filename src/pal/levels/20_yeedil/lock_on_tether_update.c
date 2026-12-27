#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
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

extern WeaponRow g_weapon_table_l20[];
extern int g_spherical_world_l20;
extern Vec4 g_zero_vector_l20 MACRO_ADDR;
extern int g_tether_beam_cooldown_l20;
extern short g_tether_slot_timers_l20[] MACRO_ADDR;
extern short g_tether_fade_values[] MACRO_ADDR;
extern short g_tether_reset_times_l20[] MACRO_ADDR;
extern short g_tether_x_offsets_l20[] MACRO_ADDR;
extern CameraSystem g_camera_l20;
extern CollisionHit g_collision_hit_l20;
extern Moby *g_target_list_l20[];
extern float g_tether_coll_line_starts[][4], g_tether_chain_steps_l20[][4];
extern Vec4 g_tether_chain_positions_l20[2][20];
extern VecQuad g_tether_l20_end_point;
extern float g_tether_chain_heights_l20[];
extern Vec4 g_tether_chain_offsets_l20[];
extern float g_tether_chain_mirror_heights_l20[];
extern TetherBoltBefore g_tether_l20_hit_headers[];
extern TetherBolt g_tether_l20_hit_nodes[];

extern float g_tether_reach_l20 __attribute__((sda));
extern float g_tether_l20_side_limit __attribute__((sda));
extern float g_tether_l20_angle_limit __attribute__((sda));
extern float g_tether_l20_wave_spacing_a __attribute__((sda));
extern float g_tether_l20_amp_start __attribute__((sda));
extern float g_tether_l20_amp_end __attribute__((sda));
extern float g_tether_height_phase_l20 __attribute__((sda));
extern float g_tether_l20_wave_speed_a __attribute__((sda));
extern float g_tether_angle_phase_l20 __attribute__((sda));
extern float g_tether_l20_wave_speed_b __attribute__((sda));
extern float g_tether_l20_wave_spacing_b __attribute__((sda));
extern float g_tether_wave_amp_c __attribute__((sda));
extern float g_tether_l20_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l20 __attribute__((sda));
extern float g_tether_l20_wave_speed_c __attribute__((sda));
extern float g_tether_l20_wave_spacing_c __attribute__((sda));
extern float g_tether_l20_jitter_min __attribute__((sda));
extern float g_tether_l20_jitter_max __attribute__((sda));
extern float g_tether_l20_vec_scale __attribute__((sda));
extern float g_tether_l20_score_weight __attribute__((sda));
extern int g_beam_halo_color_l20 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the lock-on tether. It picks the best one or two targets in front of the player and animates the chain of points between the player and them (PAL). */
void lock_l20_on_tether_update_pal(Moby *self)
{
    int locked = (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l20 * 0.05f;
    LockOnTetherVars *st = self->pvars;
    float to_target[4] __attribute__((aligned(16)));
    float vec_a[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float vec_60[4] __attribute__((aligned(16)));
    float vec_70[4] __attribute__((aligned(16)));
    float vec_80[4] __attribute__((aligned(16)));
    float vec_90[4] __attribute__((aligned(16)));
    float vec_a0[4] __attribute__((aligned(16)));
    Moby *held[128];
    float scratch_block[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_block __attribute__((aligned(16)));
    float scratch_vecs[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int got, nheld;
    float best_score = 0.0f, second_score = 0.0f;
    float len;
    float angle0, angle1;
    int n;
    Moby *t;
    int sn;
    float dist, ang, side_angle, cs, sm, score, proj, fa, fb;
    float d0;
    TargetInfo *ia;
    TargetInfo *ib;
    Moby *ta, *tb;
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
    float proj_b, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l20 = FastAddRotations(g_tether_height_phase_l20, g_tether_l20_wave_speed_a);
    g_tether_angle_phase_l20 = fast_subtract_rotations(g_tether_angle_phase_l20, g_tether_l20_wave_speed_b);
    g_tether_wave_phase_l20 = FastAddRotations(g_tether_wave_phase_l20, g_tether_l20_wave_speed_c);

    if (st->first_target == 0 || (locked && st->second_target == 0)) {
        if (st->second_target != 0) {
            st->first_target = st->second_target;
            st->u.s.first_frames = st->u.s.second_frames;
            st->second_target = 0;
            st->u.s.second_frames = 0;
        } else {
            sn = 0;
            for (t = g_target_list_l20[0]; t != 0; t = g_target_list_l20[++sn]) {
                if (t != st->first_target && t != st->second_target) {
                    if (t != 0 && t->pclass != 0 && t->pclass->type == 5) {
                        if (t->state != MOBY_FREE) {
                        if (t->state != MOBY_DELETED) {
                            if (moby_get_target_info(t) != 0) {
                                FastVecSub(to_target, t->position, st);
                                if (g_spherical_world_l20 != 0) {
                                    proj = FastVecDot(to_target, g_hero.moby->rot_rows[2]);
                                    FastVecScale(vec_a, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(vec_b, to_target, vec_a);
                                    dist = FastVecLength(vec_b);
                                } else {
                                    dist = vec_length_xy(to_target);
                                }
                                if (!(g_tether_reach_l20 < dist)) {
                                    ang = FastDiffRots(g_camera_l20.rot[2], fast_arc_tan(t->position[0] - g_camera_l20.pos[0], t->position[1] - g_camera_l20.pos[1]));
                                    if (!(g_tether_l20_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l20 != 0) {
                                            FastVecSub(vec_a, t->position, g_hero.motion.pos);
                                            proj_b = FastVecDot(vec_a, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vec_b, g_hero.moby->rot_rows[2], proj_b);
                                            FastVecSub(vec_a, vec_a, vec_b);
                                            cs = FastVecDot(vec_a, g_hero.moby->rot_rows);
                                            sm = FastVecLength(vec_a);
                                            if (sm == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(cs / sm);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(t->position[0] - g_hero.motion.pos[0], t->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_l20_side_limit < side_angle)) {
                                                fa = (g_tether_l20_angle_limit - ang) / g_tether_l20_angle_limit;
                                                fb = (g_tether_reach_l20 - dist) / g_tether_reach_l20;
                                                score = fa * g_tether_l20_score_weight + fb;
                                                if (best_score < score) {
                                                    second_score = best_score;
                                                    best_score = score;
                                                    second = best;
                                                    best = t;
                                                } else if (second_score < score) {
                                                    second = t;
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
        if (st->first_target != 0) {
            second = best;
        } else {
            st->first_target = best;
            st->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l20) != 0)
                g_tether_beam_cooldown_l20 = 8;
        }
    }
    if (second != 0 && locked) {
        d0 = fast_vec_dist(st, best->position);
        if (d0 < g_tether_reach_l20 && d0 + fast_vec_dist(best->position, second->position) < g_tether_reach_l20) {
            st->u.s.second_frames = 0;
            st->second_target = second;
        }
    }
    len = 0.0f;
    if (st->first_target != 0) {
        ia = moby_get_target_info(st->first_target);
        ta = st->first_target;
        qcopy(to_target, ta->position);
        FastVecScale(vec_a, ta->rot_rows[2], ia->aim_height);
        FastVecAdd(to_target, to_target, vec_a);
        len = fast_vec_dist(st, to_target);
        reach = len * 0.05f;
    }
    if (st->second_target != 0) {
        ib = moby_get_target_info(st->second_target);
        tb = st->second_target;
        qcopy(vec_a, tb->position);
        FastVecScale(vec_b, tb->rot_rows[2], ib->aim_height);
        FastVecAdd(vec_a, vec_a, vec_b);
        reach = (fast_vec_dist(to_target, vec_a) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l20 = 0x207F20;
    else
        g_beam_halo_color_l20 = 0x7F2020;
    vec_clear_128(vec_b);
    make_hit_descriptor(&hit1, self, 0x210000, vec_b, (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    st->point_count = 0x14;
    coll_process_hit(st, 0x10, g_hero.moby, &hit1, 0.3f);
    FastVecSub(vec_60, st->end, st);
    vec_scale_to_length(vec_60, vec_60, 1.0f);
    if (st->first_target != 0 || st->second_target != 0) {
        FastVecCross(vec_70, vec_60, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(vec_60, vec_60, vec_70, DEG(10));
    }
    got = 0;
    FastVecScale(vec_90, vec_60, reach);
    nheld = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = st->start;
        qcopy(g_tether_chain_positions_l20[0], anchor);
    }
    {
        float *anchor = st->start;
        qcopy(g_tether_chain_positions_l20[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l20_amp_start + (g_tether_l20_amp_end - g_tether_l20_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l20 + (float)i * g_tether_l20_wave_spacing_a));
        height += math_random_signed_float_range(g_tether_l20_jitter_min, g_tether_l20_jitter_max);
        old = g_tether_chain_heights_l20[i];
        g_tether_chain_heights_l20[i] = height;
        g_tether_chain_positions_l20[0][i].f[2] = g_tether_chain_positions_l20[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l20[0][i], &g_tether_chain_positions_l20[0][i]);
        FastVecSub(vec_70, &g_tether_chain_positions_l20[0][i], g_tether_chain_steps_l20[i]);
        lerp_vector(vec_80, vec_70, vec_90, 0.85f);
        {
            float cm = FastVecLength(vec_80);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l20[0][i - 1];
                qcopy(&g_tether_chain_positions_l20[0][i], prev);
            } else {
                FastVecScale(vec_80, vec_80, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l20[0][i], g_tether_chain_steps_l20[i], vec_80);
                qcopy(vec_90, vec_80);
            }
        }
        g_tether_chain_positions_l20[0][i].f[2] = g_tether_chain_positions_l20[0][i].f[2] + height;
        FastVecSub(vec_70, &g_tether_chain_positions_l20[0][i], g_tether_chain_steps_l20[i]);
        if (st->first_target != 0) {
            if (!locked || st->second_target == 0) {
                FastVecSub(scratch_block, to_target, &g_tether_chain_positions_l20[0][i]);
                length = FastVecLength(scratch_block);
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
                    FastVecScale(scratch_block, scratch_block, reach / length);
                    lerp_vector(vec_90, vec_90, scratch_block, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_block, vec_a, &g_tether_chain_positions_l20[0][i]);
                else
                    FastVecSub(scratch_block, to_target, &g_tether_chain_positions_l20[0][i]);
                length = FastVecLength(scratch_block);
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
                    FastVecScale(scratch_block, scratch_block, reach / length);
                    lerp_vector(vec_90, vec_90, scratch_block, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l20 + (float)i * g_tether_l20_wave_spacing_b);
            amp = g_tether_wave_amp_c * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l20 + (float)i * g_tether_l20_wave_spacing_c));
            qcopy(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l20[i] = height;
            g_tether_chain_positions_l20[1][i].f[2] = g_tether_chain_positions_l20[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(vec_70[0], vec_70[1]), DEG(90));
                {
                    float radial = g_tether_l20_radial_scale * FastCos(angle);
                    vec_a0[0] = FastCos(bearing) * radial;
                    vec_a0[1] = FastSin(bearing) * radial;
                    vec_a0[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l20[i], vec_a0);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[1][i], vec_a0);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[0][i]);
            g_tether_chain_positions_l20[1][i].f[2] = g_tether_chain_positions_l20[1][i].f[2] + g_tether_chain_mirror_heights_l20[fa2];
            FastVecAdd(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[1][i], &g_tether_chain_offsets_l20[fa2]);
            qcopy(vec_a0, &g_tether_chain_offsets_l20[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vec_b, &g_tether_chain_positions_l20[0][i], g_camera_l20.pos);
            if (g_spherical_world_l20 != 0) {
                float cpj = FastVecDot(vec_b, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch_block, ax, cpj);
                    FastVecSub(vec_b, vec_b, scratch_block);
                }
            } else {
                vec_b[2] = 0;
            }
            cm2 = FastVecLength(vec_b);
            if (cm2 == 0.0f)
                vec_b[2] = 1.0f;
            else
                FastVecScale(vec_b, vec_b, 1.0f / cm2);
            vec_b[3] = HIT_PUSH_MARK;
            qcopy(&hit1, vec_b);
            got = CollLine(g_tether_coll_line_starts[i], &g_tether_chain_positions_l20[0][i], 0x10, self, 0);
            if (got != 0) {
                ht = (Moby *)g_collision_hit_l20.moby;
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
                    qcopy(&g_tether_chain_positions_l20[0][i], g_collision_hit_l20.point.f);
                    {
                        short last = i;
                        st->point_count = last;
                    }
                    qcopy(st->end, g_collision_hit_l20.point.f);
                    if ((Moby *)g_collision_hit_l20.moby == 0) {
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
        qcopy(st->end, &g_tether_l20_end_point);
    if (st->first_target != 0 && (st->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hit_block.q;
        FastVecSub(scratch_block, st->first_target->position, g_camera_l20.pos);
        if (g_spherical_world_l20 != 0) {
            apj = FastVecDot(scratch_block, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], apj);
            FastVecSub(scratch_block, scratch_block, tv);
        } else {
            scratch_block[2] = 0;
        }
        vec_scale_to_length(scratch_block, scratch_block, 1.0f);
        scratch_block[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_block.a.r, self, 0x210000, scratch_block, (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_block.a.r.kind = 5;
        hit_block.a.r.strength = 3;
        hit_block.a.r.source_class = (unsigned short)self->oclass;
        an = 5;
        QueueMobyImpact(st->first_target, &hit_block.a.r);
        ainfo = moby_get_target_info(st->first_target);
        if ((float *)ainfo != 0) {
            if (ainfo->max_health == 1)
                an = 1;
        }
        {
            short result = PAL_FRAMES(an);
            st->u.s.unk_44 = result;
        }
    }
    if (st->second_target != 0 && (st->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_block, st->second_target->position, g_camera_l20.pos);
        if (g_spherical_world_l20 != 0) {
            bpj = FastVecDot(scratch_block, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_block.q, g_hero.moby->rot_rows[2], bpj);
            FastVecSub(scratch_block, scratch_block, hit_block.q);
        } else {
            scratch_block[2] = 0;
        }
        vec_scale_to_length(scratch_block, scratch_block, 1.0f);
        scratch_block[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_block.b.r, self, 0x210000, scratch_block, (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_block.b.r.kind = 5;
        hit_block.b.r.strength = 3;
        hit_block.b.r.source_class = (unsigned short)self->oclass;
        bn = 5;
        QueueMobyImpact(st->second_target, &hit_block.b.r);
        binfo = moby_get_target_info(st->second_target);
        if ((float *)binfo != 0) {
            if (binfo->max_health == 1)
                bn = 1;
        }
        {
            short result = PAL_FRAMES(bn);
            st->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = st->start;
                qcopy(hit_block.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hit_block.q, st->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l20[k]) != 0) {
            g_tether_slot_timers_l20[k] = PAL_FRAMES(g_tether_reset_times_l20[k]);
            g_tether_fade_values[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch_block, vec_60, ksize);
            math_apply_axis_rotation_to_quat(scratch_block, scratch_block, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch_block, scratch_block, g_hero.basis[2], angle0);
            qcopy(g_tether_l20_hit_nodes[k].points, hit_block.q);
            ks = 1.0f;
            FastVecAdd(&g_tether_l20_hit_nodes[k].points[1], hit_block.q, scratch_block);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_block.q + 4, &g_tether_l20_hit_headers[k].points[j1 - 1], g_camera_l20.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * ks;
                ks = -ks;
                math_apply_axis_rotation_to_quat(scratch_block, scratch_block, hit_block.q + 4, kf);
                FastVecAdd(g_tether_l20_hit_nodes[k].points + j1, &g_tether_l20_hit_headers[k].points[j1 - 1], scratch_block);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = scratch_vecs[j2];
                FastVecSub(q, g_tether_l20_hit_nodes[k].points + j2, &g_tether_l20_hit_headers[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l20_hit_nodes[k].points, hit_block.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l20_hit_nodes[k].points + j2, &g_tether_l20_hit_headers[k].points[j2 - 1], scratch_vecs[j2]);
            {
                int x = g_tether_x_offsets_l20[k];
                int y = g_tether_slot_timers_l20[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_fade_values[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch_block, vec_60, g_tether_l20_vec_scale * 1.2f);
        math_apply_axis_rotation_to_quat(scratch_block, scratch_block, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch_block, scratch_block, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(st, 0xC, tsize * 0.3f, tsize, g_beam_halo_color_l20 | 0x7F000000, 0, spin, scratch_block, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(st, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, scratch_block, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(st->end, 0xA, tsize * 0.1f, tsize, g_beam_halo_color_l20 | 0x7F000000, 0, spin, &g_zero_vector_l20, 1, 0.0f);
    }
}
