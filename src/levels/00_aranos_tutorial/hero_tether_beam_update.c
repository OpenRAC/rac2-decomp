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

extern int g_spherical_world_l00;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern int g_tether_beam_cooldown;
extern short g_tether_slot_timers_l00[] MACRO_ADDR;
extern short g_tether_beam_fades[] MACRO_ADDR;
extern short g_tether_reset_times_l00[] MACRO_ADDR;
extern short g_tether_x_offsets_l00[] MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern CollisionHit g_collision_hit_l00;
extern Moby *g_target_list_l00[];
extern float g_tether_l00_ray_starts[][4], g_tether_chain_steps_l00[][4];
extern Vec4 g_tether_chain_positions_l00[2][20];
extern VecQuad g_tether_beam_color;
extern float g_tether_chain_heights_l00[];
extern Vec4 g_tether_chain_offsets_l00[];
extern float g_tether_chain_mirror_heights_l00[];
extern TetherBoltBefore g_tether_hair_bases[];
extern TetherBolt g_tether_hair_nodes[];

extern float g_tether_reach_l00 __attribute__((sda));
extern float g_tether_beam_range __attribute__((sda));
extern float g_tether_falloff_start __attribute__((sda));
extern float g_tether_l00_wave_phase_step __attribute__((sda));
extern float g_tether_l00_amp_start __attribute__((sda));
extern float g_tether_l00_amp_end __attribute__((sda));
extern float g_tether_height_phase_l00 __attribute__((sda));
extern float g_tether_l00_wave_phase_speed __attribute__((sda));
extern float g_tether_angle_phase_l00 __attribute__((sda));
extern float g_tether_l00_swirl_phase_speed __attribute__((sda));
extern float g_tether_swirl_phase_step __attribute__((sda));
extern float g_tether_wave2_amp __attribute__((sda));
extern float g_tether_l00_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l00 __attribute__((sda));
extern float g_tether_wave2_phase_speed __attribute__((sda));
extern float g_tether_wave2_phase_step __attribute__((sda));
extern float g_tether_l00_jitter_min __attribute__((sda));
extern float g_tether_l00_jitter_max __attribute__((sda));
extern float g_tether_l00_scratch_scale __attribute__((sda));
extern float g_tether_l00_score_scale __attribute__((sda));
extern int g_beam_halo_color_l00 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the player's tether beam: finds the best nearby target, locks on to it and animates the rope. */
void hero_tether_beam_update(Moby *moby)
{
    int dual_lock = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l00 * 0.05f;
    LockOnTetherVars *rope = moby->pvars;
    float delta_vec[4] __attribute__((aligned(16)));
    float temp_vec_a[4] __attribute__((aligned(16)));
    float temp_vec_b[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));
    float beam_dir[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Moby *struck_mobys[128];
    float scratch_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_found, struck_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float target_a_distance;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int scan_index;
    float dist, heading_diff, facing_diff, side_dot, flat_length, score, proj, heading_weight, distance_weight;
    float first_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, cd;
    int mirror_index;
    Moby *struck;
    TargetInfo *struck_pvars;
    float *axial_part, axial_a;
    TargetInfo *info_a;
    int rehit_delay_a;
    float axial_b;
    TargetInfo *info_b;
    int rehit_delay_b;
    float spark_length, kf, kink_sign;
    int j1, j2;
    float *relative;
    int spin;
    float glow_size, cd2;
    Vec4 *prev;
    float proj2, flat_distance;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l00 = FastAddRotations(g_tether_height_phase_l00, g_tether_l00_wave_phase_speed);
    g_tether_angle_phase_l00 = fast_subtract_rotations(g_tether_angle_phase_l00, g_tether_l00_swirl_phase_speed);
    g_tether_wave_phase_l00 = FastAddRotations(g_tether_wave_phase_l00, g_tether_wave2_phase_speed);

    /* A free target slot: score the candidates in range by how close they are and how little the
       player has to turn to them, keeping the best two. */
    if (rope->first_target == 0 || (dual_lock && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            scan_index = 0;
            for (candidate = g_target_list_l00[0]; candidate != 0; candidate = g_target_list_l00[++scan_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(delta_vec, candidate->position, rope);
                                if (g_spherical_world_l00 != 0) {
                                    proj = FastVecDot(delta_vec, g_hero.moby->rot_rows[2]);
                                    FastVecScale(temp_vec_a, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(temp_vec_b, delta_vec, temp_vec_a);
                                    dist = FastVecLength(temp_vec_b);
                                } else {
                                    dist = vec_length_xy(delta_vec);
                                }
                                if (!(g_tether_reach_l00 < dist)) {
                                    heading_diff = FastDiffRots(g_camera_l00.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l00.pos[0], candidate->position[1] - g_camera_l00.pos[1]));
                                    if (!(g_tether_falloff_start < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_spherical_world_l00 != 0) {
                                            FastVecSub(temp_vec_a, candidate->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(temp_vec_a, g_hero.moby->rot_rows[2]);
                                            FastVecScale(temp_vec_b, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(temp_vec_a, temp_vec_a, temp_vec_b);
                                            side_dot = FastVecDot(temp_vec_a, g_hero.moby->rot_rows);
                                            flat_length = FastVecLength(temp_vec_a);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_diff = (PI / 2) - FastArcSin(side_dot / flat_length);
                                        } else {
                                            facing_diff = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_beam_range < facing_diff)) {
                                                heading_weight = (g_tether_falloff_start - heading_diff) / g_tether_falloff_start;
                                                distance_weight = (g_tether_reach_l00 - dist) / g_tether_reach_l00;
                                                score = heading_weight * g_tether_l00_score_scale + distance_weight;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown) != 0)
                g_tether_beam_cooldown = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best->position);
        if (first_distance < g_tether_reach_l00 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l00) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    target_a_distance = 0.0f;
    if (rope->first_target != 0) {
        pvars_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(delta_vec, target_a->position);
        FastVecScale(temp_vec_a, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(delta_vec, delta_vec, temp_vec_a);
        target_a_distance = fast_vec_dist(rope, delta_vec);
        segment_length = target_a_distance * 0.05f;
    }
    if (rope->second_target != 0) {
        pvars_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(temp_vec_a, target_b->position);
        FastVecScale(temp_vec_b, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(temp_vec_a, temp_vec_a, temp_vec_b);
        segment_length = (fast_vec_dist(delta_vec, temp_vec_a) + target_a_distance) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l00 = 0x207F20;
    else
        g_beam_halo_color_l00 = 0x7F2020;
    vec_clear_128(temp_vec_b);
    /* The same descriptor is applied along the first segment here and to whatever the rope
       touches below. */
    make_hit_descriptor(&hit, moby, 0x210000, temp_vec_b, (&g_weapon_table_l00[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit.kind = 5;
    hit.strength = 1;
    hit.source_class = (unsigned short)moby->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0.3f, 0x10, g_hero.moby, &hit);
    FastVecSub(beam_dir, rope->end, rope);
    vec_scale_to_length(beam_dir, beam_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(offset, beam_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(beam_dir, beam_dir, offset, DEG(10));
    }
    hit_found = 0;
    FastVecScale(step, beam_dir, segment_length);
    struck_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l00[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l00[1], anchor);
    }
    {
    int i;
    /* Each point gets a traveling wave plus jitter, keeps its distance from the one before and
       bends towards the locked target. A second strand swirls around the first. */
    for (i = 1; i < 20; i++) {
        amp = g_tether_l00_amp_start + (g_tether_l00_amp_end - g_tether_l00_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l00 + (float)i * g_tether_l00_wave_phase_step));
        height += math_random_signed_float_range(g_tether_l00_jitter_min, g_tether_l00_jitter_max);
        old_height = g_tether_chain_heights_l00[i];
        g_tether_chain_heights_l00[i] = height;
        g_tether_chain_positions_l00[0][i].f[2] = g_tether_chain_positions_l00[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l00[0][i], &g_tether_chain_positions_l00[0][i]);
        FastVecSub(offset, &g_tether_chain_positions_l00[0][i], g_tether_chain_steps_l00[i]);
        lerp_vector(segment, offset, step, 0.85f);
        {
            float cm = FastVecLength(segment);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l00[0][i - 1];
                qcopy(&g_tether_chain_positions_l00[0][i], prev);
            } else {
                FastVecScale(segment, segment, segment_length / cm);
                FastVecAdd(&g_tether_chain_positions_l00[0][i], g_tether_chain_steps_l00[i], segment);
                qcopy(step, segment);
            }
        }
        g_tether_chain_positions_l00[0][i].f[2] = g_tether_chain_positions_l00[0][i].f[2] + height;
        FastVecSub(offset, &g_tether_chain_positions_l00[0][i], g_tether_chain_steps_l00[i]);
        if (rope->first_target != 0) {
            if (!dual_lock || rope->second_target == 0) {
                FastVecSub(scratch_vec, delta_vec, &g_tether_chain_positions_l00[0][i]);
                length = FastVecLength(scratch_vec);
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
                    FastVecScale(scratch_vec, scratch_vec, segment_length / length);
                    lerp_vector(step, step, scratch_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_vec, temp_vec_a, &g_tether_chain_positions_l00[0][i]);
                else
                    FastVecSub(scratch_vec, delta_vec, &g_tether_chain_positions_l00[0][i]);
                length = FastVecLength(scratch_vec);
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
                    FastVecScale(scratch_vec, scratch_vec, segment_length / length);
                    lerp_vector(step, step, scratch_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l00 + (float)i * g_tether_swirl_phase_step);
            amp = g_tether_wave2_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l00 + (float)i * g_tether_wave2_phase_step));
            qcopy(&g_tether_chain_positions_l00[1][i], &g_tether_chain_positions_l00[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l00[i] = height;
            g_tether_chain_positions_l00[1][i].f[2] = g_tether_chain_positions_l00[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(offset[0], offset[1]), DEG(90));
                {
                    float radial = g_tether_l00_radial_scale * FastCos(angle);
                    swirl_offset[0] = FastCos(bearing) * radial;
                    swirl_offset[1] = FastSin(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l00[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l00[1][i], &g_tether_chain_positions_l00[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l00[1][i], &g_tether_chain_positions_l00[0][i]);
            g_tether_chain_positions_l00[1][i].f[2] = g_tether_chain_positions_l00[1][i].f[2] + g_tether_chain_mirror_heights_l00[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l00[1][i], &g_tether_chain_positions_l00[1][i], &g_tether_chain_offsets_l00[mirror_index]);
            qcopy(swirl_offset, &g_tether_chain_offsets_l00[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(temp_vec_b, &g_tether_chain_positions_l00[0][i], g_camera_l00.pos);
            if (g_spherical_world_l00 != 0) {
                float axial_distance = FastVecDot(temp_vec_b, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch_vec, ax, axial_distance);
                    FastVecSub(temp_vec_b, temp_vec_b, scratch_vec);
                }
            } else {
                temp_vec_b[2] = 0;
            }
            flat_distance = FastVecLength(temp_vec_b);
            if (flat_distance == 0.0f)
                temp_vec_b[2] = 1.0f;
            else
                FastVecScale(temp_vec_b, temp_vec_b, 1.0f / flat_distance);
            temp_vec_b[3] = HIT_PUSH_MARK;
            qcopy(&hit, temp_vec_b);
            hit_found = CollLine(g_tether_l00_ray_starts[i], &g_tether_chain_positions_l00[0][i], 0x10, moby, 0);
            if (hit_found != 0) {
                struck = (Moby *)g_collision_hit_l00.moby;
                if (struck != 0) {
                    struck_pvars = moby_get_target_info(struck);
                    if ((float *)struck_pvars == 0) {
                        QueueMobyImpact(struck, &hit);
                    } else if (struck->pclass == 0 || struck->pclass->type != 5) {
                        QueueMobyImpact(struck, &hit);
                    } else {
                        hit_found = 0;
                        struck_mobys[struck_count++] = struck;
                        struck->collision = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_chain_positions_l00[0][i], g_collision_hit_l00.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l00.point.f);
                    if ((Moby *)g_collision_hit_l00.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word cleared on each damageable moby the rope passed through. */
    for (n = 0; n < struck_count; n++)
        struck_mobys[n]->collision = struck_mobys[n]->pclass->collision;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_beam_color);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axial_part = hb.q;
        FastVecSub(scratch_vec, rope->first_target->position, g_camera_l00.pos);
        if (g_spherical_world_l00 != 0) {
            axial_a = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(axial_part, g_hero.moby->rot_rows[2], axial_a);
            FastVecSub(scratch_vec, scratch_vec, axial_part);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, moby, 0x210000, scratch_vec, (&g_weapon_table_l00[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)moby->oclass;
        rehit_delay_a = 5;
        QueueMobyImpact(rope->first_target, &hb.a.r);
        info_a = moby_get_target_info(rope->first_target);
        if ((float *)info_a != 0) {
            if (info_a->max_health == 1)
                rehit_delay_a = 1;
        }
        {
            short result = rehit_delay_a;
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_vec, rope->second_target->position, g_camera_l00.pos);
        if (g_spherical_world_l00 != 0) {
            axial_b = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], axial_b);
            FastVecSub(scratch_vec, scratch_vec, hb.q);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, moby, 0x210000, scratch_vec, (&g_weapon_table_l00[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)moby->oclass;
        rehit_delay_b = 5;
        QueueMobyImpact(rope->second_target, &hb.b.r);
        info_b = moby_get_target_info(rope->second_target);
        if ((float *)info_b != 0) {
            if (info_b->max_health == 1)
                rehit_delay_b = 1;
        }
        {
            short result = rehit_delay_b;
            rope->u.s.unk_46 = result;
        }
    }
    /* Four jagged five-point sparks, two at each end of the rope; each is rebuilt when its timer
       runs out and fades in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hb.q, from);
            }
            spark_length = 0.4f;
        } else {
            qcopy(hb.q, rope->end);
            spark_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l00[k]) != 0) {
            g_tether_slot_timers_l00[k] = g_tether_reset_times_l00[k];
            g_tether_beam_fades[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch_vec, beam_dir, spark_length);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], angle0);
            qcopy(g_tether_hair_nodes[k].points, hb.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_hair_nodes[k].points[1], hb.q, scratch_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_hair_bases[k].points[j1 - 1], g_camera_l00.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, hb.q + 4, kf);
                FastVecAdd(g_tether_hair_nodes[k].points + j1, &g_tether_hair_bases[k].points[j1 - 1], scratch_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                relative = tmp[j2];
                FastVecSub(relative, g_tether_hair_nodes[k].points + j2, &g_tether_hair_bases[k].points[j2 - 1]);
                relative[0] = relative[0] + math_random_signed_float_range(0.0f, 0.1f);
                relative[1] = relative[1] + math_random_signed_float_range(0.0f, 0.1f);
                relative[2] = relative[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_hair_nodes[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hair_nodes[k].points + j2, &g_tether_hair_bases[k].points[j2 - 1], tmp[j2]);
            {
                int x = g_tether_x_offsets_l00[k];
                int y = g_tether_slot_timers_l00[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_beam_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch_vec, beam_dir, g_tether_l00_scratch_scale);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.3f, glow_size, g_beam_halo_color_l00 | 0x7F000000, 0, spin, scratch_vec, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, scratch_vec, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, glow_size * 0.1f, glow_size, g_beam_halo_color_l00 | 0x7F000000, 0, spin, &g_zero_vector_l00, 0.0f, 1);
    }
}
