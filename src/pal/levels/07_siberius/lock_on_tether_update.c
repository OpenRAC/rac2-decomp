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

extern WeaponRow g_weapon_table_l07[];
extern int g_spherical_world_l07;
extern Vec4 g_zero_vector_l07 MACRO_ADDR;
extern int g_tether_beam_cooldown_l07;
extern short g_tether_slot_timers_l07[] MACRO_ADDR;
extern short g_tether_l07_fade_table[] MACRO_ADDR;
extern short g_tether_reset_times_l07[] MACRO_ADDR;
extern short g_tether_x_offsets_l07[] MACRO_ADDR;
extern CameraSystem g_camera_l07;
extern CollisionHit g_collision_hit_l07;
extern Moby *g_target_list_l07[];
extern float g_tether_l07_start_points[][4], g_tether_chain_steps_l07[][4];
extern Vec4 g_tether_chain_positions_l07[2][20];
extern VecQuad g_tether_default_point;
extern float g_tether_chain_heights_l07[];
extern Vec4 g_tether_chain_offsets_l07[];
extern float g_tether_chain_mirror_heights_l07[];
extern TetherBoltBefore g_tether_l07_hit_headers[];
extern TetherBolt g_tether_l07_nodes[];

extern float g_tether_reach_l07 __attribute__((sda));
extern float g_tether_l07_side_angle_limit __attribute__((sda));
extern float g_tether_l07_angle_limit __attribute__((sda));
extern float g_tether_l07_wave_spacing __attribute__((sda));
extern float g_tether_l07_amp_start __attribute__((sda));
extern float g_tether_l07_amp_end __attribute__((sda));
extern float g_tether_height_phase_l07 __attribute__((sda));
extern float g_tether_l07_wave_speed __attribute__((sda));
extern float g_tether_angle_phase_l07 __attribute__((sda));
extern float g_tether_l07_twist_speed __attribute__((sda));
extern float g_tether_l07_twist_spacing __attribute__((sda));
extern float g_tether_radial_amp_scale __attribute__((sda));
extern float g_tether_l07_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l07 __attribute__((sda));
extern float g_tether_radial_speed __attribute__((sda));
extern float g_tether_radial_spacing __attribute__((sda));
extern float g_tether_l07_jitter_min __attribute__((sda));
extern float g_tether_l07_jitter_max __attribute__((sda));
extern float g_tether_l07_aim_scale __attribute__((sda));
extern float g_tether_l07_score_weight __attribute__((sda));
extern int g_beam_halo_color_l07 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Per-frame update of the lock-on tether: picks up to two targets, lays out the twenty-point
   chain with waves and collision, and spawns sparks (PAL: 50 Hz timings). */
void lock_l07_on_tether_update_pal(Moby *self)
{
    int locked = (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l07 * 0.05f;
    LockOnTetherVars *st = self->pvars;
    float target_point_a[4] __attribute__((aligned(16)));
    float target_point_b[4] __attribute__((aligned(16)));
    float scratch_vec[4] __attribute__((aligned(16)));
    HitInfo shot_query __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float step_vec[4] __attribute__((aligned(16)));
    float chain_dir[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Moby *held[128];
    float temp_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_something, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int held_idx;
    Moby *candidate;
    int scan_idx;
    float dist, ang, side_angle, cos_part, side_len, score, proj, fa, fb;
    float dist_to_best;
    TargetInfo *info_a;
    TargetInfo *info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int mirror_idx;
    Moby *hit_target;
    TargetInfo *hit_info;
    float *proj_buf, proj_a;
    TargetInfo *class_info_a;
    int hit_code_a;
    float proj_b;
    TargetInfo *class_info_b;
    int hit_code_b;
    float ksize, kf, ks;
    int j1, j2;
    float *q;
    int spin;
    float tsize, cd2;
    Vec4 *prev;
    float proj2, ray_len;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l07 = FastAddRotations(g_tether_height_phase_l07, g_tether_l07_wave_speed);
    g_tether_angle_phase_l07 = fast_subtract_rotations(g_tether_angle_phase_l07, g_tether_l07_twist_speed);
    g_tether_wave_phase_l07 = FastAddRotations(g_tether_wave_phase_l07, g_tether_radial_speed);

    if (st->first_target == 0 || (locked && st->second_target == 0)) {
        if (st->second_target != 0) {
            st->first_target = st->second_target;
            st->u.s.first_frames = st->u.s.second_frames;
            st->second_target = 0;
            st->u.s.second_frames = 0;
        } else {
            scan_idx = 0;
            for (candidate = g_target_list_l07[0]; candidate != 0; candidate = g_target_list_l07[++scan_idx]) {
                if (candidate != st->first_target && candidate != st->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(target_point_a, candidate->position, st);
                                if (g_spherical_world_l07 != 0) {
                                    proj = FastVecDot(target_point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(target_point_b, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(scratch_vec, target_point_a, target_point_b);
                                    dist = FastVecLength(scratch_vec);
                                } else {
                                    dist = vec_length_xy(target_point_a);
                                }
                                if (!(g_tether_reach_l07 < dist)) {
                                    ang = FastDiffRots(g_camera_l07.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l07.pos[0], candidate->position[1] - g_camera_l07.pos[1]));
                                    if (!(g_tether_l07_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l07 != 0) {
                                            FastVecSub(target_point_b, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(target_point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(scratch_vec, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(target_point_b, target_point_b, scratch_vec);
                                            cos_part = FastVecDot(target_point_b, g_hero.moby->rot_rows);
                                            side_len = FastVecLength(target_point_b);
                                            if (side_len == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(cos_part / side_len);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_l07_side_angle_limit < side_angle)) {
                                                fa = (g_tether_l07_angle_limit - ang) / g_tether_l07_angle_limit;
                                                fb = (g_tether_reach_l07 - dist) / g_tether_reach_l07;
                                                score = fa * g_tether_l07_score_weight + fb;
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
        if (st->first_target != 0) {
            second = best;
        } else {
            st->first_target = best;
            st->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l07) != 0)
                g_tether_beam_cooldown_l07 = 8;
        }
    }
    if (second != 0 && locked) {
        dist_to_best = fast_vec_dist(st, best->position);
        if (dist_to_best < g_tether_reach_l07 && dist_to_best + fast_vec_dist(best->position, second->position) < g_tether_reach_l07) {
            st->u.s.second_frames = 0;
            st->second_target = second;
        }
    }
    len = 0.0f;
    if (st->first_target != 0) {
        info_a = moby_get_target_info(st->first_target);
        target_a = st->first_target;
        qcopy(target_point_a, target_a->position);
        FastVecScale(target_point_b, target_a->rot_rows[2], info_a->aim_height);
        FastVecAdd(target_point_a, target_point_a, target_point_b);
        len = fast_vec_dist(st, target_point_a);
        reach = len * 0.05f;
    }
    if (st->second_target != 0) {
        info_b = moby_get_target_info(st->second_target);
        target_b = st->second_target;
        qcopy(target_point_b, target_b->position);
        FastVecScale(scratch_vec, target_b->rot_rows[2], info_b->aim_height);
        FastVecAdd(target_point_b, target_point_b, scratch_vec);
        reach = (fast_vec_dist(target_point_a, target_point_b) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l07 = 0x207F20;
    else
        g_beam_halo_color_l07 = 0x7F2020;
    vec_clear_128(scratch_vec);
    make_hit_descriptor(&shot_query, self, 0x210000, scratch_vec, (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    shot_query.kind = 5;
    shot_query.strength = 1;
    shot_query.source_class = (unsigned short)self->oclass;
    st->point_count = 0x14;
    coll_process_hit(st, 0x10, g_hero.moby, &shot_query, 0.3f);
    FastVecSub(aim_dir, st->end, st);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (st->first_target != 0 || st->second_target != 0) {
        FastVecCross(link_offset, aim_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, link_offset, DEG(10));
    }
    hit_something = 0;
    FastVecScale(chain_dir, aim_dir, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = st->start;
        qcopy(g_tether_chain_positions_l07[0], anchor);
    }
    {
        float *anchor = st->start;
        qcopy(g_tether_chain_positions_l07[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l07_amp_start + (g_tether_l07_amp_end - g_tether_l07_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l07 + (float)i * g_tether_l07_wave_spacing));
        height += math_random_signed_float_range(g_tether_l07_jitter_min, g_tether_l07_jitter_max);
        old = g_tether_chain_heights_l07[i];
        g_tether_chain_heights_l07[i] = height;
        g_tether_chain_positions_l07[0][i].f[2] = g_tether_chain_positions_l07[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l07[0][i], &g_tether_chain_positions_l07[0][i]);
        FastVecSub(link_offset, &g_tether_chain_positions_l07[0][i], g_tether_chain_steps_l07[i]);
        lerp_vector(step_vec, link_offset, chain_dir, 0.85f);
        {
            float chain_len = FastVecLength(step_vec);
            if (chain_len == 0.0f) {
                prev = &g_tether_chain_positions_l07[0][i - 1];
                qcopy(&g_tether_chain_positions_l07[0][i], prev);
            } else {
                FastVecScale(step_vec, step_vec, reach / chain_len);
                FastVecAdd(&g_tether_chain_positions_l07[0][i], g_tether_chain_steps_l07[i], step_vec);
                qcopy(chain_dir, step_vec);
            }
        }
        g_tether_chain_positions_l07[0][i].f[2] = g_tether_chain_positions_l07[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_chain_positions_l07[0][i], g_tether_chain_steps_l07[i]);
        if (st->first_target != 0) {
            if (!locked || st->second_target == 0) {
                FastVecSub(temp_vec, target_point_a, &g_tether_chain_positions_l07[0][i]);
                length = FastVecLength(temp_vec);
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
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(chain_dir, chain_dir, temp_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(temp_vec, target_point_b, &g_tether_chain_positions_l07[0][i]);
                else
                    FastVecSub(temp_vec, target_point_a, &g_tether_chain_positions_l07[0][i]);
                length = FastVecLength(temp_vec);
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
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(chain_dir, chain_dir, temp_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l07 + (float)i * g_tether_l07_twist_spacing);
            amp = g_tether_radial_amp_scale * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l07 + (float)i * g_tether_radial_spacing));
            qcopy(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l07[i] = height;
            g_tether_chain_positions_l07[1][i].f[2] = g_tether_chain_positions_l07[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(link_offset[0], link_offset[1]), DEG(90));
                {
                    float radial = g_tether_l07_radial_scale * FastCos(angle);
                    side_shift[0] = FastCos(bearing) * radial;
                    side_shift[1] = FastSin(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l07[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[1][i], side_shift);
        } else {
            mirror_idx = 0x15 - i;
            qcopy(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[0][i]);
            g_tether_chain_positions_l07[1][i].f[2] = g_tether_chain_positions_l07[1][i].f[2] + g_tether_chain_mirror_heights_l07[mirror_idx];
            FastVecAdd(&g_tether_chain_positions_l07[1][i], &g_tether_chain_positions_l07[1][i], &g_tether_chain_offsets_l07[mirror_idx]);
            qcopy(side_shift, &g_tether_chain_offsets_l07[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch_vec, &g_tether_chain_positions_l07[0][i], g_camera_l07.pos);
            if (g_spherical_world_l07 != 0) {
                float ray_proj = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
                {
                    char *up_axis = g_hero.moby->rot_rows[2];
                    FastVecScale(temp_vec, up_axis, ray_proj);
                    FastVecSub(scratch_vec, scratch_vec, temp_vec);
                }
            } else {
                scratch_vec[2] = 0;
            }
            ray_len = FastVecLength(scratch_vec);
            if (ray_len == 0.0f)
                scratch_vec[2] = 1.0f;
            else
                FastVecScale(scratch_vec, scratch_vec, 1.0f / ray_len);
            scratch_vec[3] = HIT_PUSH_MARK;
            qcopy(&shot_query, scratch_vec);
            hit_something = CollLine(g_tether_l07_start_points[i], &g_tether_chain_positions_l07[0][i], 0x10, self, 0);
            if (hit_something != 0) {
                hit_target = (Moby *)g_collision_hit_l07.moby;
                if (hit_target != 0) {
                    hit_info = moby_get_target_info(hit_target);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_target, &shot_query);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &shot_query);
                    } else {
                        hit_something = 0;
                        held[held_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_something != 0) {
                    qcopy(&g_tether_chain_positions_l07[0][i], g_collision_hit_l07.point.f);
                    {
                        short last = i;
                        st->point_count = last;
                    }
                    qcopy(st->end, g_collision_hit_l07.point.f);
                    if ((Moby *)g_collision_hit_l07.moby == 0) {
                        st->first_target = 0;
                        st->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (held_idx = 0; held_idx < held_count; held_idx++)
        held[held_idx]->collision = held[held_idx]->pclass->collision;
    if (hit_something == 0)
        qcopy(st->end, &g_tether_default_point);
    if (st->first_target != 0 && (st->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        proj_buf = hit_buf.q;
        FastVecSub(temp_vec, st->first_target->position, g_camera_l07.pos);
        if (g_spherical_world_l07 != 0) {
            proj_a = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(proj_buf, g_hero.moby->rot_rows[2], proj_a);
            FastVecSub(temp_vec, temp_vec, proj_buf);
        } else {
            temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, temp_vec, (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        hit_code_a = 5;
        QueueMobyImpact(st->first_target, &hit_buf.a.r);
        class_info_a = moby_get_target_info(st->first_target);
        if ((float *)class_info_a != 0) {
            if (class_info_a->max_health == 1)
                hit_code_a = 1;
        }
        {
            short result = PAL_FRAMES(hit_code_a);
            st->u.s.unk_44 = result;
        }
    }
    if (st->second_target != 0 && (st->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp_vec, st->second_target->position, g_camera_l07.pos);
        if (g_spherical_world_l07 != 0) {
            proj_b = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], proj_b);
            FastVecSub(temp_vec, temp_vec, hit_buf.q);
        } else {
            temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, temp_vec, (&g_weapon_table_l07[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        hit_code_b = 5;
        QueueMobyImpact(st->second_target, &hit_buf.b.r);
        class_info_b = moby_get_target_info(st->second_target);
        if ((float *)class_info_b != 0) {
            if (class_info_b->max_health == 1)
                hit_code_b = 1;
        }
        {
            short result = PAL_FRAMES(hit_code_b);
            st->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = st->start;
                qcopy(hit_buf.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hit_buf.q, st->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l07[k]) != 0) {
            g_tether_slot_timers_l07[k] = PAL_FRAMES(g_tether_reset_times_l07[k]);
            g_tether_l07_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(temp_vec, aim_dir, ksize);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[2], angle0);
            qcopy(g_tether_l07_nodes[k].points, hit_buf.q);
            ks = 1.0f;
            FastVecAdd(&g_tether_l07_nodes[k].points[1], hit_buf.q, temp_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l07_hit_headers[k].points[j1 - 1], g_camera_l07.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * ks;
                ks = -ks;
                math_apply_axis_rotation_to_quat(temp_vec, temp_vec, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_l07_nodes[k].points + j1, &g_tether_l07_hit_headers[k].points[j1 - 1], temp_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = jitter[j2];
                FastVecSub(q, g_tether_l07_nodes[k].points + j2, &g_tether_l07_hit_headers[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l07_nodes[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l07_nodes[k].points + j2, &g_tether_l07_hit_headers[k].points[j2 - 1], jitter[j2]);
            {
                int x = g_tether_x_offsets_l07[k];
                int y = g_tether_slot_timers_l07[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_l07_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(temp_vec, aim_dir, g_tether_l07_aim_scale * 1.2f);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(st, 0xC, tsize * 0.3f, tsize, g_beam_halo_color_l07 | 0x7F000000, 0, spin, temp_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(st, 0xC, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, temp_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(st->end, 0xA, tsize * 0.1f, tsize, g_beam_halo_color_l07 | 0x7F000000, 0, spin, &g_zero_vector_l07, 1, 0.0f);
    }
}
