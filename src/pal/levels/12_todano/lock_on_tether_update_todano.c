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


extern WeaponRow g_weapon_table_l12[];
extern int g_spherical_world_l12;
extern Vec4 g_zero_vector_l12 MACRO_ADDR;
extern int g_tether_beam_cooldown_l12;
extern short g_tether_slot_timers_l12[] MACRO_ADDR;
extern short g_tether_l12_segment_fades[] MACRO_ADDR;
extern short g_tether_reset_times_l12[] MACRO_ADDR;
extern short g_tether_x_offsets_l12[] MACRO_ADDR;
extern CameraSystem g_camera_l12;
extern CollisionHit g_collision_hit_l12;
extern Moby *g_target_list_l12[];
extern float g_tether_l12_start_points[][4], g_tether_chain_steps_l12[][4];
extern Vec4 g_tether_chain_positions_l12[2][20];
extern VecQuad g_tether_l12_end_point;
extern float g_tether_chain_heights_l12[];
extern Vec4 g_tether_chain_offsets_l12[];
extern float g_tether_chain_mirror_heights_l12[];
extern TetherBoltBefore g_tether_l12_hit_headers[];
extern TetherBolt g_tether_l12_nodes[];

extern float g_tether_reach_l12 __attribute__((sda));
extern float g_tether_max_side_angle __attribute__((sda));
extern float g_tether_l12_max_angle __attribute__((sda));
extern float g_tether_l12_wave_spacing __attribute__((sda));
extern float g_tether_l12_amp_start __attribute__((sda));
extern float g_tether_l12_amp_end __attribute__((sda));
extern float g_tether_height_phase_l12 __attribute__((sda));
extern float g_tether_l12_wave_speed __attribute__((sda));
extern float g_tether_angle_phase_l12 __attribute__((sda));
extern float g_tether_l12_swirl_speed __attribute__((sda));
extern float g_tether_l12_swirl_spacing __attribute__((sda));
extern float g_tether_l12_amp_scale __attribute__((sda));
extern float g_tether_l12_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l12 __attribute__((sda));
extern float g_tether_l12_amp_phase_speed __attribute__((sda));
extern float g_tether_l12_amp_phase_spacing __attribute__((sda));
extern float g_tether_l12_jitter_min __attribute__((sda));
extern float g_tether_l12_jitter_max __attribute__((sda));
extern float g_tether_l12_vec_scale __attribute__((sda));
extern float g_tether_l12_score_weight __attribute__((sda));
extern int g_beam_halo_color_l12 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the lock-on tether each frame: picks up to two locked targets, bends the twenty rope points toward them, collides the rope and queues hits on the targets, and spawns the glow spots and sparks (PAL: 50 Hz timers). */
void lock_on_tether_update_todano_pal(Moby *self)
{
    int locked = (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l12 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float lock_a_point[4] __attribute__((aligned(16)));
    float tmp_a[4] __attribute__((aligned(16)));
    float tmp_b[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float seg_delta[4] __attribute__((aligned(16)));
    float seg_step[4] __attribute__((aligned(16)));
    float steer[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Moby *held[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter_points[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_found, held_count;
    float best_score = 0.0f, second_score = 0.0f;
    float len;
    float angle_yaw, angle_pitch;
    int n;
    Moby *target;
    int scan_index;
    float lock_dist, heading_diff, side_angle, side_cos, side_len, lock_score, axis_proj, angle_factor, reach_factor;
    float dist_best;
    TargetInfo *info_a;
    TargetInfo *info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, countdown;
    int mirror_index;
    Moby *hit_target;
    TargetInfo *hit_info;
    float *axis_buf, axis_proj_a;
    TargetInfo *impact_info_a;
    int damage_a;
    float axis_proj_b;
    TargetInfo *impact_info_b;
    int damage_b;
    float spark_size, spark_angle, spark_sign;
    int j1, j2;
    float *q;
    int spin;
    float glow_size, countdown_b;
    Vec4 *prev_point;
    float axis_proj2, hit_dir_len;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l12 = FastAddRotations(g_tether_height_phase_l12, g_tether_l12_wave_speed);
    g_tether_angle_phase_l12 = fast_subtract_rotations(g_tether_angle_phase_l12, g_tether_l12_swirl_speed);
    g_tether_wave_phase_l12 = FastAddRotations(g_tether_wave_phase_l12, g_tether_l12_amp_phase_speed);

    if (rope->first_target == 0 || (locked && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            scan_index = 0;
            for (target = g_target_list_l12[0]; target != 0; target = g_target_list_l12[++scan_index]) {
                if (target != rope->first_target && target != rope->second_target) {
                    if (target != 0 && target->pclass != 0 && target->pclass->type == 5) {
                        if (target->state != MOBY_FREE) {
                        if (target->state != MOBY_DELETED) {
                            if (moby_get_target_info(target) != 0) {
                                FastVecSub(lock_a_point, target->position, rope);
                                if (g_spherical_world_l12 != 0) {
                                    axis_proj = FastVecDot(lock_a_point, g_hero.moby->rot_rows[2]);
                                    FastVecScale(tmp_a, g_hero.moby->rot_rows[2], axis_proj);
                                    FastVecSub(tmp_b, lock_a_point, tmp_a);
                                    lock_dist = FastVecLength(tmp_b);
                                } else {
                                    lock_dist = vec_length_xy(lock_a_point);
                                }
                                if (!(g_tether_reach_l12 < lock_dist)) {
                                    heading_diff = FastDiffRots(g_camera_l12.rot[2], fast_arc_tan(target->position[0] - g_camera_l12.pos[0], target->position[1] - g_camera_l12.pos[1]));
                                    if (!(g_tether_l12_max_angle < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `side_len` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l12 != 0) {
                                            FastVecSub(tmp_a, target->position, g_hero.motion.pos);
                                            axis_proj2 = FastVecDot(tmp_a, g_hero.moby->rot_rows[2]);
                                            FastVecScale(tmp_b, g_hero.moby->rot_rows[2], axis_proj2);
                                            FastVecSub(tmp_a, tmp_a, tmp_b);
                                            side_cos = FastVecDot(tmp_a, g_hero.moby->rot_rows);
                                            side_len = FastVecLength(tmp_a);
                                            if (side_len == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(side_cos / side_len);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(target->position[0] - g_hero.motion.pos[0], target->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_max_side_angle < side_angle)) {
                                                angle_factor = (g_tether_l12_max_angle - heading_diff) / g_tether_l12_max_angle;
                                                reach_factor = (g_tether_reach_l12 - lock_dist) / g_tether_reach_l12;
                                                lock_score = angle_factor * g_tether_l12_score_weight + reach_factor;
                                                if (best_score < lock_score) {
                                                    second_score = best_score;
                                                    best_score = lock_score;
                                                    second = best;
                                                    best = target;
                                                } else if (second_score < lock_score) {
                                                    second = target;
                                                    second_score = lock_score;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l12) != 0)
                g_tether_beam_cooldown_l12 = 8;
        }
    }
    if (second != 0 && locked) {
        dist_best = fast_vec_dist(rope, best->position);
        if (dist_best < g_tether_reach_l12 && dist_best + fast_vec_dist(best->position, second->position) < g_tether_reach_l12) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    len = 0.0f;
    if (rope->first_target != 0) {
        info_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(lock_a_point, target_a->position);
        FastVecScale(tmp_a, target_a->rot_rows[2], info_a->aim_height);
        FastVecAdd(lock_a_point, lock_a_point, tmp_a);
        len = fast_vec_dist(rope, lock_a_point);
        reach = len * 0.05f;
    }
    if (rope->second_target != 0) {
        info_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(tmp_a, target_b->position);
        FastVecScale(tmp_b, target_b->rot_rows[2], info_b->aim_height);
        FastVecAdd(tmp_a, tmp_a, tmp_b);
        reach = (fast_vec_dist(lock_a_point, tmp_a) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l12 = 0x207F20;
    else
        g_beam_halo_color_l12 = 0x7F2020;
    vec_clear_128(tmp_b);
    make_hit_descriptor(&hit1, self, 0x210000, tmp_b, (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero.moby, &hit1, 0.3f);
    FastVecSub(rope_dir, rope->end, rope);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(seg_delta, rope_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, seg_delta, DEG(10));
    }
    hit_found = 0;
    FastVecScale(steer, rope_dir, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l12[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l12[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l12_amp_start + (g_tether_l12_amp_end - g_tether_l12_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l12 + (float)i * g_tether_l12_wave_spacing));
        height += math_random_signed_float_range(g_tether_l12_jitter_min, g_tether_l12_jitter_max);
        old = g_tether_chain_heights_l12[i];
        g_tether_chain_heights_l12[i] = height;
        g_tether_chain_positions_l12[0][i].f[2] = g_tether_chain_positions_l12[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l12[0][i], &g_tether_chain_positions_l12[0][i]);
        FastVecSub(seg_delta, &g_tether_chain_positions_l12[0][i], g_tether_chain_steps_l12[i]);
        lerp_vector(seg_step, seg_delta, steer, 0.85f);
        {
            float cm = FastVecLength(seg_step);
            if (cm == 0.0f) {
                prev_point = &g_tether_chain_positions_l12[0][i - 1];
                qcopy(&g_tether_chain_positions_l12[0][i], prev_point);
            } else {
                FastVecScale(seg_step, seg_step, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l12[0][i], g_tether_chain_steps_l12[i], seg_step);
                qcopy(steer, seg_step);
            }
        }
        g_tether_chain_positions_l12[0][i].f[2] = g_tether_chain_positions_l12[0][i].f[2] + height;
        FastVecSub(seg_delta, &g_tether_chain_positions_l12[0][i], g_tether_chain_steps_l12[i]);
        if (rope->first_target != 0) {
            if (!locked || rope->second_target == 0) {
                FastVecSub(scratch, lock_a_point, &g_tether_chain_positions_l12[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        countdown = IntToFloat(0x13 - i);
                        reach = length / countdown;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(steer, steer, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, tmp_a, &g_tether_chain_positions_l12[0][i]);
                else
                    FastVecSub(scratch, lock_a_point, &g_tether_chain_positions_l12[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        countdown = IntToFloat(9 - i);
                        reach = length / countdown;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        countdown_b = IntToFloat(0x13 - i);
                        reach = length / countdown_b;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(steer, steer, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l12 + (float)i * g_tether_l12_swirl_spacing);
            amp = g_tether_l12_amp_scale * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l12 + (float)i * g_tether_l12_amp_phase_spacing));
            qcopy(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l12[i] = height;
            g_tether_chain_positions_l12[1][i].f[2] = g_tether_chain_positions_l12[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(seg_delta[0], seg_delta[1]), DEG(90));
                {
                    float radial = g_tether_l12_radial_scale * FastCos(angle);
                    swirl_offset[0] = FastCos(bearing) * radial;
                    swirl_offset[1] = FastSin(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l12[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[0][i]);
            g_tether_chain_positions_l12[1][i].f[2] = g_tether_chain_positions_l12[1][i].f[2] + g_tether_chain_mirror_heights_l12[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l12[1][i], &g_tether_chain_positions_l12[1][i], &g_tether_chain_offsets_l12[mirror_index]);
            qcopy(swirl_offset, &g_tether_chain_offsets_l12[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(tmp_b, &g_tether_chain_positions_l12[0][i], g_camera_l12.pos);
            if (g_spherical_world_l12 != 0) {
                float cpj = FastVecDot(tmp_b, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(tmp_b, tmp_b, scratch);
                }
            } else {
                tmp_b[2] = 0;
            }
            hit_dir_len = FastVecLength(tmp_b);
            if (hit_dir_len == 0.0f)
                tmp_b[2] = 1.0f;
            else
                FastVecScale(tmp_b, tmp_b, 1.0f / hit_dir_len);
            tmp_b[3] = HIT_PUSH_MARK;
            qcopy(&hit1, tmp_b);
            hit_found = CollLine(g_tether_l12_start_points[i], &g_tether_chain_positions_l12[0][i], 0x10, self, 0);
            if (hit_found != 0) {
                hit_target = (Moby *)g_collision_hit_l12.moby;
                if (hit_target != 0) {
                    hit_info = moby_get_target_info(hit_target);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_target, &hit1);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &hit1);
                    } else {
                        hit_found = 0;
                        held[held_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_chain_positions_l12[0][i], g_collision_hit_l12.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l12.point.f);
                    if ((Moby *)g_collision_hit_l12.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < held_count; n++)
        held[n]->collision = held[n]->pclass->collision;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_l12_end_point);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axis_buf = hit_buf.q;
        FastVecSub(scratch, rope->first_target->position, g_camera_l12.pos);
        if (g_spherical_world_l12 != 0) {
            axis_proj_a = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(axis_buf, g_hero.moby->rot_rows[2], axis_proj_a);
            FastVecSub(scratch, scratch, axis_buf);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        damage_a = 5;
        QueueMobyImpact(rope->first_target, &hit_buf.a.r);
        impact_info_a = moby_get_target_info(rope->first_target);
        if ((float *)impact_info_a != 0) {
            if (impact_info_a->max_health == 1)
                damage_a = 1;
        }
        {
            short result = PAL_FRAMES(damage_a);
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, rope->second_target->position, g_camera_l12.pos);
        if (g_spherical_world_l12 != 0) {
            axis_proj_b = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], axis_proj_b);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_weapon_table_l12[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        damage_b = 5;
        QueueMobyImpact(rope->second_target, &hit_buf.b.r);
        impact_info_b = moby_get_target_info(rope->second_target);
        if ((float *)impact_info_b != 0) {
            if (impact_info_b->max_health == 1)
                damage_b = 1;
        }
        {
            short result = PAL_FRAMES(damage_b);
            rope->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hit_buf.q, from);
            }
            spark_size = 0.4f;
        } else {
            qcopy(hit_buf.q, rope->end);
            spark_size = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l12[k]) != 0) {
            g_tether_slot_timers_l12[k] = PAL_FRAMES(g_tether_reset_times_l12[k]);
            g_tether_l12_segment_fades[k] = 0;
            angle_yaw = math_random_signed_float_range(DEG(30), DEG(60));
            angle_pitch = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, rope_dir, spark_size);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle_pitch);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle_yaw);
            qcopy(g_tether_l12_nodes[k].points, hit_buf.q);
            spark_sign = 1.0f;
            FastVecAdd(&g_tether_l12_nodes[k].points[1], hit_buf.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l12_hit_headers[k].points[j1 - 1], g_camera_l12.pos);
                spark_angle = math_random_float_range(DEG(10), DEG(55)) * spark_sign;
                spark_sign = -spark_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, spark_angle);
                FastVecAdd(g_tether_l12_nodes[k].points + j1, &g_tether_l12_hit_headers[k].points[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = jitter_points[j2];
                FastVecSub(q, g_tether_l12_nodes[k].points + j2, &g_tether_l12_hit_headers[k].points[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l12_nodes[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l12_nodes[k].points + j2, &g_tether_l12_hit_headers[k].points[j2 - 1], jitter_points[j2]);
            {
                int x = g_tether_x_offsets_l12[k];
                int y = g_tether_slot_timers_l12[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                spark_angle = IntToFloat(x);
                spark_angle = spark_angle / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - spark_angle) * 32.0f);
                g_tether_l12_segment_fades[k] = fade;
            }
        }
    }
    {
        angle_yaw = math_random_signed_float_range(DEG(30), DEG(60));
        angle_pitch = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, rope_dir, g_tether_l12_vec_scale * 1.2f);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle_pitch);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle_yaw);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xC, glow_size * 0.3f, glow_size, g_beam_halo_color_l12 | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xC, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xA, glow_size * 0.1f, glow_size, g_beam_halo_color_l12 | 0x7F000000, 0, spin, &g_zero_vector_l12, 1, 0.0f);
    }
}
