#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"
#include "vector_math.h"

#include "pvars/guided_rocket.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "game/weapons.h"
#include "enums/item_id.h"
#include "pal_frames.h"

extern CollisionHit g_collision_hit_l00 __attribute__((aligned(16)));
extern CameraSystem g_camera_l00;
extern f32 g_guided_rocket_turn_rate __attribute__((sda));
extern Moby *SelectBestTargetInCone(void *, void *, int *, float, float, int, int, int,
                           float, float, float, int, int);
extern void part_spawn_hit_sparks_l00_pal(void *, int, int);
extern int StartAttachedEffect_pal(char *, int, Moby *);
extern char *guided_rocket_create_pal(Moby *, void *, int, int, int, int);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void rocket_draw_trail_pal(void *);

/* Flies the guided rocket (class 2170) each frame: steers toward its target, bounces off or explodes on hits, updates its trail, and removes it when it ends (PAL: 50 Hz speeds). */
void guided_rocket_update_pal(Moby *rocket)
{
    f32 old_position[4] __attribute__((aligned(16)));
    f32 view_dir[4] __attribute__((aligned(16)));
    f32 aim_offset[4] __attribute__((aligned(16)));
    f32 previous_position[4] __attribute__((aligned(16)));
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    HitInfo hit_query __attribute__((aligned(16)));
    f32 jitter_offset[4] __attribute__((aligned(16)));
    f32 side_offset[4] __attribute__((aligned(16)));
    f32 mat[16] __attribute__((aligned(16)));
    int found;
    GuidedRocketVars *vars;
    char *base;
    int *slot_offsets;
    char *ribbons;
    char *slots;
    char *flags;
    Moby *target;
    Moby *split_rocket;
    GuidedRocketVars *split_vars;
    float *info;
    TargetInfo *target_health;
    TargetInfo *target_info;
    float range;
    WeaponRow *weapon;
    int max_bounces;
    u64 state_bits;
    u64 state_bits2;
    float turn;
    float split_angle;
    float roll;
    float speed;
    float ribbon_width;
    float glow;
    float jitter;
    int hit_moby;
    int target_lost;
    Moby *b8;
    int j1, j2, j3, j5, j6, n;
    VoicePoolRow *se1;
    VoicePoolRow *ended_voice;
    char *trail_record, *split_trail_record, *follower, *split_follower, *history_point;
    int glow_color_a;
    int glow_color_b;
    int coll_flags;
    HitInfo *query_out;

    vars = rocket->pvars;
    base = (char *)level_get_slot_body(vars->key, vars->slot_handle);
    if (base == 0) {
        effect_slot_free(vars->effect_slot);
        DeleteMoby(rocket);
        return;
    }
    slot_offsets = level_get_slot_header(vars->key, vars->slot_handle);
    slots = base + slot_offsets[0];
    flags = base + slot_offsets[1];
    ribbons = base + slot_offsets[2];
    qcopy(old_position, rocket->position);
    gravity_get_up_direction(rocket->position, view_dir, 1);
    vec_transform_or_copy(rocket->position, rocket->position);
    vec_transform_or_copy(vars->aim_point, vars->aim_point);
    FastVecSub(aim_offset, vars->aim_point, g_hero.motion.pos);
    math_apply_axis_rotation_to_quat(aim_offset, aim_offset, g_hero.gravity_dir, -g_hero.motion.platform_carry[3]);
    FastVecAdd(vars->aim_point, aim_offset, g_hero.motion.pos);
    qcopy(previous_position, rocket->position);
    switch (rocket->state) {
    case 0:
        if (FastDecTimer(&vars->timer) != 0) {
            rocket->state = 1;
        }
        FastDecTimer(&vars->timer_18);
        if (vars->wants_target != 0) {
            Moby *lock_target;
            vars->wants_target = 0;
            lock_target = g_hero.lock_target;
            if (lock_target != 0 && lock_target->state != MOBY_FREE && lock_target->state != MOBY_DELETED) {
                vars->target_moby = lock_target;
            } else {
                vars->target_moby = SelectBestTargetInCone(rocket->position, vars, &found, DEG(180), DEG(180), 0, 0, 0,
                                                     12.0f, DEG(180), DEG(180), 1, 0);
            }
            if (vars->target_moby != 0) {
                vars->is_controlled = 0;
                vars->frames = 10;
                vars->timer_18 = 0;
            }
        }
        turn = 0.0f;
        target_lost = 0;
        target = vars->target_moby;
        if (target == 0 || target->state == MOBY_FREE || target->state == MOBY_DELETED
            || target->draw_dist == 0 || !(target->flags & MOBY_IS_TARGET)
            || ((target_health = moby_get_target_info(target)) != 0 && target_health->health <= turn)) {
            target_lost = 1;
        }
        if (vars->target_moby != 0 && target_lost == 0) {
            if (vars->timer_18 == 0) {
                target_info = moby_get_target_info(vars->target_moby);
                if (target_info != 0) {
                    FastVecScale(vec_b, view_dir, target_info->aim_height);
                    FastVecAdd(vec_a, vars->target_moby->position, vec_b);
                } else {
                    qcopy(vec_a, vars->target_moby->position);
                }
                turn = missile_steer_toward_target(rocket, vec_a, view_dir);
            }
        } else {
            vars->target_moby = 0;
            if (vars->has_aim_point != 0) {
                turn = missile_steer_toward_target(rocket, vars->aim_point, view_dir);
                FastVecAdd(vec_a, rocket->position, vars);
                FastVecSub(vec_b, vars->aim_point, vec_a);
                if (FastVecDot(vec_b, vars) < 0.0f) {
                    vars->has_aim_point = 0;
                }
            }
        }
        part_steer_effect_direction(vars->effect_slot, vars, 0);
        hit_query.flags = 0x10000;
        hit_query.source = rocket;
        hit_query.has_push = 1;
        hit_query.damage = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->damage;
        qcopy(hit_query.push.f, vars);
        vec_scale_to_length(hit_query.push.f, hit_query.push.f, 1.0f);
        hit_query.kind = 1;
        hit_query.push.f[3] = HIT_PUSH_MARK;
        hit_query.strength = 1;
        hit_query.source_class = (u16)rocket->oclass;
        FastVecAdd(rocket->position, rocket->position, vars);
        if (rocket->position[0] < 2.0f || rocket->position[0] > 1021.0f
            || rocket->position[1] < 2.0f || rocket->position[1] > 1021.0f
            || rocket->position[2] < 2.0f || rocket->position[2] > 1021.0f) {
            if (vars->trail_index >= 0) {
                ((int *)flags)[vars->trail_index] = 0;
                moby_trail_end(slots + vars->trail_index * 0x150);
                vars->trail_index = -1;
            }
            if (vars->sound != -1) {
                se1 = VOICE_ROW(vars->sound);
                if ((char *)se1->voice.moby == rocket && se1->voice.state != VOICE_FREE) {
                    snd_stop_voice(vars->sound);
                }
            }
            vars->sound = -1;
            effect_slot_free(vars->effect_slot);
            DeleteMoby(rocket);
            return;
        }
        if (vars->timer_18 != 0) {
            coll_flags = 2;
            query_out = 0;
        } else {
            query_out = &hit_query;
            coll_flags = 0;
        }
        if (CollLine(previous_position, rocket->position, coll_flags | 0x10, g_hero.moby, query_out) != 0) {
            qcopy(rocket->position, g_collision_hit_l00.point.f);
            part_spawn_hit_sparks_l00_pal(g_collision_hit_l00.point.f, 10, vars->bounces_left == 0);
            vars->has_aim_point = 0;
            hit_moby = 0;
            if ((char *)g_collision_hit_l00.moby != 0) {
                hit_moby = g_collision_hit_l00.surface < 1;
            }
            if (hit_moby != 0) {
                info = (TargetInfo *)moby_get_target_info(g_collision_hit_l00.moby);
                if (info != 0) {
                    if (*(u8 *)((char *)info + 9) == 1) {
                        PlayMobySound(3, 0, rocket);
                    } else {
                        PlayMobySound(4, 0, rocket);
                    }
                } else {
                    PlayMobySound(2, 0, rocket);
                }
                if ((char *)g_collision_hit_l00.moby == vars->target_moby) {
                    weapon = &g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]];
                    range = weapon->damage;
                    if (info != 0 && info[0] <= range) {
                        vars->target_moby = 0;
                        vars->wants_target = 1;
                    }
                }
                vars->bounces += 1;
                max_bounces = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level ? 2 : 3;
                if (vars->bounces >= max_bounces) {
                    rocket->state = 1;
                }
                if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level != 0) {
                    StartAttachedEffect_pal((char *)g_collision_hit_l00.moby, 0x41, rocket->parent);
                } else {
                    StartAttachedEffect_pal((char *)g_collision_hit_l00.moby, 0x16, rocket->parent);
                }
            } else {
                PlayMobySound(2, 0, rocket);
            }
            if (vars->boost == 1.0f && hit_moby != 0) {
                FastVecCross(vec_a, vars, rocket->rot_rows[2]);
                math_apply_axis_rotation_to_quat(vars, vars, vec_a, -math_random_float_range(DEG(10), DEG(35)));
                vars->boost = 2.0f;
            } else {
                if (hit_moby != 0) {
                    qcopy(vec_a, (char *)g_collision_hit_l00.moby + 0xE0);
                } else {
                    FastVecScale(vec_a, g_collision_hit_l00.normal.f, 0.0009765625f);
                    vec_scale_to_length(vec_a, vec_a, 1.0f);
                }
                reflect_vector(vars, vars, vec_a);
                FastVecScale(vec_b, vec_a, 0.2f);
                FastVecAdd(rocket->position, rocket->position, vec_b);
                if (vars->target_moby == 0) {
                    vars->wants_target = 1;
                }
                vars->boost = 2.0f;
            }
            if (hit_moby != 0) {
                vars->timer_18 = PAL_FRAMES(10);
                vars->is_controlled = 1;
                vars->frames = 0;
                if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level != 0 && vars->bounces_left != 0) {
                    vars->bounces_left = 0;
                    gravity_get_up_direction(rocket->position, vec_a, 1);
                    split_angle = math_random_signed_float_range(DEG(45), DEG(80));
                    math_build_axis_angle_quat(vec_b, vec_a, split_angle);
                    vec_rotate_by_quaternion(vars, vars, vec_b);
                    split_rocket = guided_rocket_create_pal(rocket->parent, rocket->position, 0, vars->slot_handle, 0, 0);
                    if (split_rocket != 0) {
                        split_vars = split_rocket->pvars;
                        rocket->scale = rocket->scale * 0.5f;
                        split_rocket->scale = split_rocket->scale * 0.5f;
                        if (vars->trail_index >= 0) {
                            trail_record = slots + vars->trail_index * 0x150;
                            for (j1 = 0; j1 < *(int *)(trail_record + 0x148); j1++) {
                                follower = ((char **)(trail_record + 0x120))[j1];
                                if (follower != 0) {
                                    *(f32 *)(follower + 0x2C) = *(f32 *)(follower + 0x2C) * 0.5f;
                                }
                            }
                        }
                        if (split_vars->trail_index >= 0) {
                            split_trail_record = slots + split_vars->trail_index * 0x150;
                            for (j2 = 0; j2 < *(int *)(split_trail_record + 0x148); j2++) {
                                split_follower = ((char **)(split_trail_record + 0x120))[j2];
                                if (split_follower != 0) {
                                    *(f32 *)(split_follower + 0x2C) = *(f32 *)(split_follower + 0x2C) * 0.5f;
                                }
                            }
                        }
                        qcopy(split_rocket->position, rocket->position);
                        b8 = rocket->parent;
                        for (j3 = 0; j3 < 3; j3++) {
                            qcopy((char *)split_rocket + 0xC0 + j3 * 16, (char *)rocket + 0xC0 + j3 * 16);
                        }
                        qcopy(split_rocket->rot, rocket->rot);
                        qcopy(split_vars, vars);
                        split_rocket->parent = b8;
                        math_build_axis_angle_quat(vec_b, vec_a, -split_angle);
                        vec_rotate_by_quaternion(split_vars, split_vars, vec_b);
                    }
                }
            }
        }
        /* One word read covers the homing delay at +0x18 and the flag at +0x1A. */
        state_bits = *(u32 *)&vars->timer_18;
        if (state_bits == 0x10000) {
            if (vars->target_moby == 0) {
                vars->is_controlled = 0;
            } else {
                FastVecSub(vec_a, vars->target_moby->position, rocket->position);
                if (FastVecDot(vars, vec_a) >= 0.0f) {
                    vars->is_controlled = 0;
                }
            }
        }
        if (vars->target_moby != 0 && (state_bits2 = *(u32 *)&vars->timer_18) == 0) {
            FastVecSub(vec_a, vars->target_moby->position, rocket->position);
            if (FastVecDot(vars, vec_a) < 0.0f) {
                vars->is_controlled = 1;
                vars->timer_18 = PAL_FRAMES(10);
            }
        }
        vec_scale_to_length(rocket->rot_rows, vars, 1.0f);
        FastVecCross(rocket->rot_rows[1], rocket->rot_rows, view_dir);
        vec_scale_to_length(rocket->rot_rows[1], rocket->rot_rows[1], 1.0f);
        FastVecCross(rocket->rot_rows[2], rocket->rot_rows[1], rocket->rot_rows);
        roll = -turn * DEG(60);
        if (roll == 0.0f) {
            roll = -DEG(4);
            if (vars->angle_58 > 0.0f) {
                roll = DEG(4);
            }
        }
        vars->angle_58 = math_move_angle_toward_target(vars->angle_58, roll, 0.05f);
        if (math_fabs(vars->angle_58) > 1e-05f) {
            math_build_axis_angle_quat(vec_a, rocket->rot_rows, vars->angle_58);
            vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], vec_a);
            vec_rotate_by_quaternion(rocket->rot_rows[2], rocket->rot_rows[2], vec_a);
        }
        vars->angle_28 = FastAddRotations(vars->angle_28, DEG(24));
        if (math_fabs(vars->angle_28) > 1e-05f) {
            math_build_axis_angle_quat(vec_a, rocket->rot_rows[2], vars->angle_28);
            vec_rotate_by_quaternion(rocket->rot_rows, rocket->rot_rows, vec_a);
            vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], vec_a);
        }
        rocket->rot_rows[0][3] = rocket->rot_rows[1][3] = rocket->rot_rows[2][3] = 0.0f;
        speed = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->shot_speed * PAL_SPEED(PER_SEC(1));
        vec_scale_to_length(vars, vars, speed + (PAL_SPEED(0.25f) - speed) * turn);
        if (vars->trail_index >= 0) {
            for (n = vars->trail_length - 1; n > 0; n--) {
                history_point = (char *)(n * 16 + ((int *)base)[vars->trail_index]);
                qcopy(history_point, history_point - 16);
                vec_transform_or_copy(history_point, history_point);
            }
            qcopy(((char **)base)[vars->trail_index], previous_position);
            if (vars->trail_length < 40) {
                vars->trail_length += 1;
            }
            if (fast_dec_word_timer(&vars->timer_60) != 0) {
                ribbon_width = 0.5f;
                if (vars->bounces_left == 0) {
                    ribbon_width = 0.25f;
                }
                FastVecSub(vec_a, rocket->position, g_camera_l00.pos);
                FastVecCross(vec_b, vec_a, rocket->rot_rows[2]);
                vec_scale_to_length(vec_b, vec_b, ribbon_width);
                FastVecSub(((char **)ribbons)[vars->trail_index], rocket->position, vec_b);
                jitter = math_random_signed_float_range(0.0f, 0.1f);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->trail_index], ((char **)ribbons)[vars->trail_index], jitter_offset);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x60, rocket->position, vec_b);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x60, ((char **)ribbons)[vars->trail_index] + 0x60, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.666f);
                FastVecSub(((char **)ribbons)[vars->trail_index] + 0x10, rocket->position, side_offset);
                jitter = jitter + math_random_signed_float_range(0.0f, 0.1f);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x10, ((char **)ribbons)[vars->trail_index] + 0x10, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.666f);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x50, rocket->position, side_offset);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x50, ((char **)ribbons)[vars->trail_index] + 0x50, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.333f);
                FastVecSub(((char **)ribbons)[vars->trail_index] + 0x20, rocket->position, side_offset);
                jitter = jitter + math_random_signed_float_range(0.0f, 0.1f);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x20, ((char **)ribbons)[vars->trail_index] + 0x20, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.333f);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x40, rocket->position, side_offset);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x40, ((char **)ribbons)[vars->trail_index] + 0x40, jitter_offset);
                qcopy(((char **)ribbons)[vars->trail_index] + 0x30, rocket->position);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter + math_random_signed_float_range(0.0f, 0.1f));
                FastVecAdd(((char **)ribbons)[vars->trail_index] + 0x30, ((char **)ribbons)[vars->trail_index] + 0x30, jitter_offset);
                for (j5 = 0; j5 < 7; j5++) {
                    *(f32 *)(((char **)ribbons)[vars->trail_index] + j5 * 16 + 0xC) = 0.15f;
                }
                vars->timer_60 = 3;
            } else {
                for (j6 = 0; j6 < 7; j6++) {
                    FastVecSub(jitter_offset, old_position, ((char **)ribbons)[vars->trail_index] + j6 * 16);
                    FastVecAdd(((char **)ribbons)[vars->trail_index] + j6 * 16, jitter_offset, rocket->position);
                    *(f32 *)(((char **)ribbons)[vars->trail_index] + j6 * 16 + 0xC) = 0.15f;
                }
            }
            gfx_register_overlay_draw_callback(rocket_draw_trail_pal, rocket);
        }
        vars->spin = FastAddRotations(vars->spin, g_guided_rocket_turn_rate * PAL_SPEED(DEG_PER_SEC(1)));
        glow = FastSin(vars->spin) * 0.5f + 0.5f;
        if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level != 0) {
            if (vars->bounces_left != 0) {
                glow_color_a = 0xFF0A0A;
                glow_color_b = 0xFF7F7F;
            } else {
                glow_color_a = 0xFF7FFF;
                glow_color_b = 0xFF7FFF;
            }
        } else {
            glow_color_a = 0x0A0AFF;
            glow_color_b = 0x7F7FFF;
        }
        rocket->glow_color = FastTweenColor(glow_color_a, glow_color_b, glow) | 0xFF000000;
        if (vars->trail_index >= 0) {
            copy_matrix_rotation(mat, rocket->rot_rows);
            mat_get_euler_angles(mat, rocket->rot);
            moby_trail_update(slots + vars->trail_index * 0x150, 0);
        }
        if (snd_is_voice_playing_for_owner(rocket, vars->sound) == 0) {
            vars->sound = PlayMobySound(1, 4, rocket);
        }
        break;
    case 1:
        if (vars->trail_index >= 0) {
            ((int *)flags)[vars->trail_index] = 0;
            moby_trail_end(slots + vars->trail_index * 0x150);
            vars->trail_index = -1;
        }
        if (vars->sound != -1) {
            ended_voice = VOICE_ROW(vars->sound);
            if ((char *)ended_voice->voice.moby == rocket && ended_voice->voice.state != VOICE_FREE) {
                snd_stop_voice(vars->sound);
            }
        }
        vars->sound = -1;
        part_spawn_explosion_with_sparks_pal(rocket, rocket->position, -1, 0.5f, 5.0f);
        effect_slot_free(vars->effect_slot);
        DeleteMoby(rocket);
        break;
    }
}
