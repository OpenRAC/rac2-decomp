#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_spark_slot_pool MACRO_ADDR;
extern int FloatToInt(float), math_random_int_range(int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_set_state(void *, int, int), anim_start_blended_pal(void *, int, int, int);
extern float g_coll_ground_height;
extern SoundVoices g_sound_state;
extern char g_default_effect_vector[16] MACRO_ADDR;
extern u8 *g_moby_pool_start MACRO_ADDR;

extern char g_str_hover_enemy_debug[];
extern void STUB_printf(const char *, ...);
extern void gfx_register_overlay_draw_callback(void (*)(char *), char *);
extern int fast_dec_word_timer(void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits_pal(void *, int, int);
extern int math_random_int_below(int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern int IsPointInCuboid(void *, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int math_is_value_within_step_pal(void *, float);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void hover_enemy_update_body_group_pal(char *);
extern void hover_enemy_draw_effects(char *);
extern void hover_enemy_tick_timers(char *);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby_pal(char *, void *, void *, int, int, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern char *g_path_table[];
extern int flag_set_second_pending(char *);
extern int moby_dispatch_action_by_kind_pal(char *, char *);

/* func_PAL_003198A4, the PAL copy of func_00318340: the same C, with the 50 Hz values and scales. */
void hover_enemy_update_pal(Moby *obj)
{
    f32 muzzle_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 aim_dir[4] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *pv = obj->pvars;
    char *tgt13;
    Moby *tgt10;
    Moby *tgt16;
    f32 *pos;
    s32 *path;
    int id;
    int mode0, mode2, flags, state_now;
    float h13, h12, floor12, y12, diff12, h5, diff5, dist10, dot, dist11, dist16, sx, sy, sz;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (obj->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (pv->waits_for_wake != 0 && flag_is_third_pending_set(obj) == 0)
            break;
        if (flag_set_second_pending(obj) != 0)
            moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        mode0 = pv->aim.found;
        if (mode0 == 1 && pv->is_alert != 0) {
            if (fast_dec_word_timer((u8 *)pv + 0x2D0) != 0) {
                moby_set_state(obj, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (obj->next_seq != mode0)
                    anim_start_blended_pal(obj, 1, 0, 3);
            }
        } else if (pv->sees_target != 0) {
            moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            pv->sees_target = 0;
            if (pv->walk_timer < 250)
                pv->walk_timer = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(obj) != 0) {
            moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
            obj->anim_speed = 1.0f;
        }
        mode2 = pv->aim.found;
        if (mode2 == 1 && pv->is_alert != 0) {
            moby_set_state(obj, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (obj->next_seq != mode2)
                anim_start_blended_pal(obj, 1, 0, 3);
        } else if (pv->walk_timer == 0) {
            moby_set_state(obj, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (obj->next_seq != 2)
                anim_start_blended_pal(obj, 2, 0, 8);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(obj) != 0)
            moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (pv->aim.found == 1 && pv->is_alert != 0) {
            if (fast_dec_word_timer(&pv->alert_delay) == 0)
                break;
        } else {
            if (pv->sees_target == 0 || pv->is_alert == 0)
                break;
            pv->sees_target = 0;
        }
        moby_set_state(obj, HOVER_ENEMY_DROPS, HOVER_ENEMY_FIGHTS);
        if (obj->next_seq != 0x19)
            anim_start_blended_pal(obj, 0x19, 0, 3);
        break;
    case HOVER_ENEMY_FIGHTS:
        if (flag_set_second_pending(obj) != 0) {
            moby_set_controller_speed_limits(obj, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            obj->anim_speed = 1.0f;
        }
        if (pv->aim.found != 1 && obj->state != HOVER_ENEMY_DROPS && obj->state != HOVER_ENEMY_COMES_DOWN && obj->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            pv->walk_timer = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            if (pv->keeps_aiming != 0) {
                moby_set_state(obj, HOVER_ENEMY_AIMS, HOVER_ENEMY_WAITS_HIGH);
                if (obj->next_seq != 0xB)
                    anim_start_blended_pal(obj, 0xB, 0, 0x11);
            }
        }
        break;
    case HOVER_ENEMY_IS_HIT:
        if (flag_set_first_pending(obj) != 0)
            pv->info.hit_timer = 0x32;
        flags = moby_dispatch_action_by_kind_pal(obj, &pv->reaction);
        if ((flags & 1) || pv->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks_pal(obj, obj->position, -1, 1.0f, 13.0f);
            SetDeathBits_pal(obj, 0, 3);
            DeleteMoby(obj);
            return;
        }
        if (flags & 2) {
            if (pv->aim.found == 1) {
                moby_set_state(obj, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, 5);
            } else {
                moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (obj->next_seq != 6)
                    anim_start_blended_pal(obj, 6, 0, 8);
                pv->walk_timer = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            }
            if (pv->is_alert != 1)
                pv->is_alert = 1;
        }
        break;
    }

    switch (obj->state) {
    case HOVER_ENEMY_STANDS:
        break;
    case HOVER_ENEMY_TURNS:
        if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
            moby_turn_toward_target(obj);
        } else {
            moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
            if (obj->next_seq != 0x1E)
                anim_start_blended_pal(obj, 0x1E, 0, 5);
        }
        break;
    case HOVER_ENEMY_AIMS:
        moby_scale_owner_words_by_angles(0.06981318f, 0.062831864f, obj, &pv->aim_pitch, 0.015707966f, &pv->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        tgt13 = pv->aim.moby;
        pv->air_frames += 1;
        if (tgt13 != 0) {
            moby_turn_toward_position(obj, tgt13, &pv->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&obj->rot[1], 0.0f, &pv->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            math_spring_float_to_goal(obj->rot, 0.0f, &pv->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            h13 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            if (obj->position[2] - h13 > 0.05f) {
                obj->position[2] -= h13 * 0.00025f;
            } else {
                moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
                if (obj->next_seq != 0xE)
                    anim_start_blended_pal(obj, 0xE, 0, 2);
            }
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(obj, HOVER_ENEMY_COMES_DOWN, -1);
                if (obj->next_seq != 0x1A)
                    anim_start_blended_pal(obj, 0x1A, 0, 0xC);
            }
        }
        break;
    case HOVER_ENEMY_COMES_DOWN:
        pv->air_frames += 1;
        moby_turn_toward_target(obj);
        h12 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        y12 = obj->position[2];
        floor12 = pv->fight_height;
        diff12 = y12 - h12;
        h12 -= 3.0f;
        if (floor12 != -1.0f && y12 <= floor12) {
            if (group_is_moby_member(obj) == 0) {
                moby_set_state(obj, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (obj->next_seq != 0x1D)
                    anim_start_blended_pal(obj, 0x1D, 0, 2);
            } else {
                pv->volleys = 0;
                group_claim_lead_token(obj);
                moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (diff12 > 0.05f) {
            math_step_value_toward_target(&obj->position[2], &pv->height_velocity, h12, 0.020000001f, 0.19600002f, 0.20000002f);
        } else {
            STUB_printf(g_str_hover_enemy_debug, pv->air_frames);
            moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
            if (obj->next_seq != 0xE)
                anim_start_blended_pal(obj, 0xE, 0, 2);
        }
        break;
    case HOVER_ENEMY_MOVES_UP_OR_DOWN:
        if (flag_set_first_pending(obj) != 0) {
            *(VecQuad *)pv->hover_place = *(VecQuad *)obj->position;
            if (pv->takes_turns != 0)
                pv->hover_place[2] = pv->fight_height + math_random_float_range(4.0f, 7.0f);
            else
                pv->hover_place[2] = pv->fight_height + math_random_float_range(-3.0f, 3.0f);
        }
        if (fast_vec_dist(obj->position, pv->hover_place) < 0.05f) {
            pv->volleys = 0;
            moby_set_state(obj, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
        }
        pv->air_frames += 1;
        moby_turn_toward_target(obj);
        math_step_value_toward_target(&obj->position[2], &pv->height_velocity, pv->hover_place[2], 0.0050000004f, 0.0050000004f, 0.20000002f);
        break;
    case HOVER_ENEMY_STARTS_FALL:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, HOVER_ENEMY_FALLS, -1);
            if (obj->next_seq != 0xD)
                anim_start_blended_pal(obj, 0xD, 0, 0xC);
        }
        break;
    case HOVER_ENEMY_FALLS:
        if (pv->aim.moby != 0) {
            math_spring_float_to_goal(&obj->rot[1], 0.0f, &pv->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            euler_rotation_basis(obj->rot_rows, obj->rot);
            moby_turn_toward_position(obj, pv->aim.moby, &pv->turn_velocity, 0.001f, 0.01f, 0.1f);
            h5 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            diff5 = obj->position[2] - h5;
            h5 -= 3.0f;
            if (diff5 > 0.05f) {
                math_step_value_toward_target(&obj->position[2], &pv->height_velocity, h5, 0.030000001f, 0.19600002f, 0.3f);
            } else {
                moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
                if (obj->next_seq != 0xE)
                    anim_start_blended_pal(obj, 0xE, 0, 2);
            }
        }
        break;
    case HOVER_ENEMY_LANDS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
            if (obj->next_seq != 0x1E)
                anim_start_blended_pal(obj, 0x1E, 0, 5);
            obj->position[2] = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        }
        break;
    case HOVER_ENEMY_NOTICES:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(obj, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            moby_set_state(obj, HOVER_ENEMY_TURNS, -1);
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 5);
        }
        break;
    case HOVER_ENEMY_SHOOTS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
                moby_set_state(obj, HOVER_ENEMY_TURNS, -1);
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, 5);
            } else if (g_hero.damage_source_moby == (u8 *)obj || math_random_int_below(6) == 1) {
                moby_set_state(obj, HOVER_ENEMY_CLAWS, -1);
                if (obj->next_seq != 0x10)
                    anim_start_blended_pal(obj, 0x10, 0, 6);
            }
        }
        dist10 = moby_get_anim_value(obj);
        if (math_is_value_within_step_pal(obj, 17.0f) != 0) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            tgt10 = pv->aim.moby;
            if (tgt10 == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                pos = target_pos;
            } else {
                if (tgt10 == 0)
                    break;
                qcopy(target_pos, tgt10->position);
                pos = target_pos;
                target_pos[2] += tgt10->bsphere[3] * 0.0009765625f;
            }
            if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
                FastVecSub(to_target, pos, muzzle_pos);
                qcopy(aim_dir, g_default_effect_vector);
                aim_dir[0] = 1.0f;
                matrix_mul_vec3(aim_dir, aim_dir, obj->rot_rows);
                FastVecCross(axis, aim_dir, to_target);
                dot = FastVecDot(aim_dir, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, 0.17453294f);
            } else {
                FastVecSub(aim_dir, pos, muzzle_pos);
            }
            vec_scale_to_length(aim_dir, aim_dir, 0.40000004f);
            part_spawn_spinning_effect_moby_pal(obj, aim_dir, muzzle_pos, 0, 0, pv->info.damage);
        } else if (dist10 < 17.0f && obj->next_seq == 0x1E) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(obj, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
                if (obj->next_seq != 0x1E)
                    anim_start_blended_pal(obj, 0x1E, 0, 5);
            } else {
                moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
                if (obj->next_seq != 0x1E)
                    anim_start_blended_pal(obj, 0x1E, 0, 5);
            }
        }
        dist11 = moby_get_anim_value(obj);
        if (obj->seq == 0x10 && (dist11 <= 5.0f || (dist11 >= 12.0f && dist11 <= 15.0f)))
            pv->claw_hits = 1;
        else
            pv->claw_hits = 0;
        break;
    case HOVER_ENEMY_FLIES_IN:
        if (flag_set_first_pending(obj) != 0) {
            pv->path_position = 0.0f;
            pv->path_velocity = 0.0f;
        }
        if (pv->launched == 0) {
            if (IsPointInCuboid(&g_hero.motion, pv->start_area) != 0)
                pv->launched = 1;
        } else {
            path = (s32 *)g_path_table[pv->launch_path];
            math_step_value_toward_target(&pv->path_position, &pv->path_velocity, (f32)(*path - 1), 0.020000001f, 0.002f, 0.40000004f);
            path_sample_position(path, 0, obj->position, obj->rot, 0, pv->path_position);
            euler_rotation_basis(obj->rot_rows, obj->rot);
            if ((f32)(*path - 1) <= pv->path_position)
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
        }
        break;
    case HOVER_ENEMY_SHOOTS_IN_AIR:
        if ((obj->anim_flags & MOBY_ANIM_ENDED) && group_is_moby_member(obj) != 0) {
            pv->volleys += 1;
            if (pv->takes_turns != 0) {
                if (pv->volleys >= 3 && group_pass_lead_token(obj) != 0) {
                    moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                    if (obj->next_seq != 0x1A)
                        anim_start_blended_pal(obj, 0x1A, 0, 0xC);
                }
            } else {
                moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                if (obj->next_seq != 0x1A)
                    anim_start_blended_pal(obj, 0x1A, 0, 0xC);
            }
        }
        dist16 = moby_get_anim_value(obj);
        if (math_is_value_within_step_pal(obj, 16.0f) != 0) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            tgt16 = pv->aim.moby;
            if (tgt16 == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                pos = target_pos;
            } else {
                if (tgt16 == 0)
                    break;
                qcopy(target_pos, tgt16->position);
                pos = target_pos;
                target_pos[2] += tgt16->bsphere[3] * 0.0009765625f;
            }
            FastVecSub(aim_dir, pos, muzzle_pos);
            vec_scale_to_length(aim_dir, aim_dir, 0.40000004f);
            PlayMobySound(0xB, 0, obj);
            part_spawn_spinning_effect_moby_pal(obj, aim_dir, muzzle_pos, 0, 0, pv->info.damage);
        } else if (dist16 < 17.0f && obj->next_seq == 0x1E) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            sx = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            sy = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            sz = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(muzzle_pos, g_default_effect_vector, 3, 0x808080, 9, 0x4F, 0, 0, sx, sy, sz);
        }
        break;
    }

    state_now = obj->state;
    if (state_now == 12 || state_now == 13 || state_now == 14 || state_now == 16) {
        VoicePoolRow *recA;
        recA = VOICE_ROW(pv->hover_sound);
        if ((char *)recA->voice.moby != obj || recA->voice.state == VOICE_FREE)
            pv->hover_sound = PlayMobySound(10, 4, obj);
    } else {
        VoicePoolRow *recB;
        id = pv->hover_sound;
        if (id != -1) {
            recB = VOICE_ROW(id);
            if ((char *)recB->voice.moby == obj && recB->voice.state != VOICE_FREE)
                snd_stop_voice(id);
        }
        pv->hover_sound = -1;
    }
    hover_enemy_update_body_group_pal(obj);
    hover_enemy_tick_timers(obj);
    gfx_register_overlay_draw_callback(hover_enemy_draw_effects, obj);
}

/* func_00318340 is in 00318340.c. */
/* func_00319780 is in 00319780-g8.c. */

/* Sets up the hovering enemy the first time it runs: speeds, sizes, start position and first animation (PAL: 50 Hz timings). */
void hover_enemy_init_pal(Moby *self)
{
    HoverEnemyVars *data = self->pvars;
    data->info.look_range = FloatToInt(15.0f);
    data->info.look_height = FloatToInt(12.0f);
    self->scale *= 1.1f;
    self->flags |= MOBY_OWN_MATRIX | MOBY_MIRRORED;
    data->blocks.move = &data->move.radius;
    data->info.weight=3;
    data->reaction.state=17;
    data->reaction.behavior=4;
    data->reaction.area_path=*(s32 *)&data->unk_220[80];
    data->reaction.air_anim=13;
    data->reaction.big_hit=0.30000001192092896f;
    data->reaction.small_hit=0.05000000074505806f;
    data->reaction.rise_speed=0.080000006f;
    data->reaction.gravity=0.006f;
    data->reaction.fall_gravity=0.012f;
    data->reaction.radius=0.5f;
    data->reaction.height=0.5f;
    data->reaction.bounce=0.4000000059604645f;
    data->reaction.speed=0.120000005f;
    if ((float)*(s32 *)&data->unk_2E4[4]>0.0f) data->reaction.min_height=(float)*(s32 *)&data->unk_2E4[4];
    data->move.gravity=0.0f;
    data->move.max_slope=12.56637191772461f;
    data->move.radius=0.800000011920929f;
    data->move.clearance=0.5f;
    data->move.max_step_up=0.4f;
    data->move.max_step_down=0.4000000059604645f;
    data->move.walk_angle=0.523598849773407f;
    data->move.flags|=5;
    moby_set_controller_speed_limits(self,0.0048f,0.120000005f,0.0016755164f,0.12566373f);
    qcopy(data->unk_220,self->position);
    *(f32 *)&data->unk_220[16]=1.0f;
    *(f32 *)&data->unk_220[28]=3.0f;
    *(f32 *)&data->unk_220[32]=10.0f;
    *(s32 *)&data->unk_2D4[4]=math_random_int_range(100,583);
    *(f32 *)data->unk_294*=0.01745329424738884f;
    data->unk_220[48]=176;
    data->unk_220[49]=128;
    data->unk_220[50]=64;
    data->hover_sound=1;
    *(f32 *)&data->unk_2B0[12]=0.0f;
    data->air_frames=0;
    qcopy(data->unk_340,self->position);
    data->height_velocity=0.0f;
    data->claw_hits=0;
    *(s32 *)data->unk_2CC=0;
    data->launched=0;
    moby_transform_joint_to_world(self,0,&data->unk_2E4[12]);
    qcopy(data->joint_0,&data->unk_2E4[12]);
    *(f32 *)&data->unk_2E4[20]+=20.0f;
    if (CollLine(data->joint_0,&data->unk_2E4[12],0,self,0))
        *(f32 *)&data->unk_2E4[20]=g_coll_ground_height;
    data->move.flags|=4;
    self->flags|=MOBY_OWN_MATRIX;
    data->move.max_slope=12.56637191772461f;
    data->move.flags|=1;
    if (data->keeps_aiming==0) {
        if (data->launch_path!=-1) {
            moby_set_state(self,HOVER_ENEMY_FLIES_IN,HOVER_ENEMY_FIGHTS);
            if (self->next_seq!=7) anim_start_blended_pal(self,7,0,0);
        } else {
            moby_set_state(self,1,HOVER_ENEMY_IS_CALM);
            if (self->next_seq!=0) anim_start_blended_pal(self,0,0,0);
        }
    } else {
        moby_set_state(self,HOVER_ENEMY_AIMS,HOVER_ENEMY_WAITS_HIGH);
        if (self->next_seq!=11) anim_start_blended_pal(self,11,0,0);
    }
}

