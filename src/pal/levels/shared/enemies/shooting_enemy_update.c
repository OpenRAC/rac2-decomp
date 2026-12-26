#include "include_asm.h"
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern SoundVoices g_sound_state;

extern char g_default_vector[16] MACRO_ADDR;
extern char *g_launch_path_table[];
extern char g_str_shooting_enemy_debug[];
extern void STUB_printf(const char *, ...);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern int fast_dec_word_timer(void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int IsPointInCuboid(void *, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int math_is_value_within_step(void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern int flag_set_second_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void hover_enemy_update_body_group(char *);
extern void hover_enemy_draw_effects(char *);
extern void hover_enemy_tick_timers(char *);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby(char *, void *, void *, int, int, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);

/* func_PAL_L00_003C1478, the PAL copy of func_L00_003BD7E0: the same C, with the 50 Hz rates and timers. */
void shooting_enemy_update_pal(Moby *moby)
{
    f32 joint_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 aim_dir[4] __attribute__((aligned(16)));
    f32 cross_axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *vars = moby->pvars;
    char *tgt13;
    Moby *tgt10;
    Moby *tgt16;
    f32 *pos;
    s32 *path;
    int id;
    int mode0, mode2, flags, st;
    float h13, h12, floor12, y12, diff12, h5, diff5, dist10, dot, dist11, dist16, sx, sy, sz;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (moby->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (vars->waits_for_wake != 0 && flag_is_third_pending_set(moby) == 0)
            break;
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        mode0 = vars->aim.found;
        if (mode0 == 1 && vars->is_alert != 0) {
            if (fast_dec_word_timer((u8 *)vars + 0x2D0) != 0) {
                moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != mode0)
                    anim_start_blended(moby, 1, 0, 3);
            }
        } else if (vars->sees_target != 0) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            vars->sees_target = 0;
            if (vars->walk_timer < 250)
                vars->walk_timer = (math_random_int_range(0x1E0, 0x258) * 5 + 2) / 6;
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
            moby->anim_speed = 1.0f;
        }
        mode2 = vars->aim.found;
        if (mode2 == 1 && vars->is_alert != 0) {
            moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != mode2)
                anim_start_blended(moby, 1, 0, 3);
        } else if (vars->walk_timer == 0) {
            moby_set_state(moby, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 8);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (vars->aim.found == 1 && vars->is_alert != 0) {
            if (fast_dec_word_timer(&vars->alert_delay) == 0)
                break;
        } else {
            if (vars->sees_target == 0 || vars->is_alert == 0)
                break;
            vars->sees_target = 0;
        }
        moby_set_state(moby, HOVER_ENEMY_DROPS, HOVER_ENEMY_FIGHTS);
        if (moby->next_seq != 0x19)
            anim_start_blended(moby, 0x19, 0, 3);
        break;
    case HOVER_ENEMY_FIGHTS:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            moby->anim_speed = 1.0f;
        }
        if (vars->aim.found != 1 && moby->state != HOVER_ENEMY_DROPS && moby->state != HOVER_ENEMY_COMES_DOWN && moby->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 8);
            vars->walk_timer = (math_random_int_range(0x244, 0x258) * 5 + 2) / 6;
            if (vars->keeps_aiming != 0) {
                moby_set_state(moby, HOVER_ENEMY_AIMS, HOVER_ENEMY_WAITS_HIGH);
                if (moby->next_seq != 0xB)
                    anim_start_blended(moby, 0xB, 0, 0x11);
            }
        }
        break;
    case HOVER_ENEMY_IS_HIT:
        if (flag_set_first_pending(moby) != 0)
            vars->info.hit_timer = 0x32;
        flags = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if ((flags & 1) || vars->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
            SetDeathBits(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if (flags & 2) {
            if (vars->aim.found == 1) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 5);
            } else {
                moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (moby->next_seq != 6)
                    anim_start_blended(moby, 6, 0, 8);
                vars->walk_timer = (math_random_int_range(0x244, 0x258) * 5 + 2) / 6;
            }
            if (vars->is_alert != 1)
                vars->is_alert = 1;
        }
        break;
    }

    switch (moby->state) {
    case HOVER_ENEMY_STANDS:
        break;
    case HOVER_ENEMY_TURNS:
        if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
            moby_turn_toward_target(moby);
        } else {
            moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
            if (moby->next_seq != 0x1E)
                anim_start_blended(moby, 0x1E, 0, 5);
        }
        break;
    case HOVER_ENEMY_AIMS:
        moby_scale_owner_words_by_angles(0.06981318f, 0.062831864f, moby, &vars->aim_pitch, 0.015707966f, &vars->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        tgt13 = vars->aim.moby;
        vars->air_frames += 1;
        if (tgt13 != 0) {
            moby_turn_toward_position(moby, tgt13, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &vars->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            math_spring_float_to_goal(moby->rot, 0.0f, &vars->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            h13 = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            if (moby->position[2] - h13 > 0.05f) {
                moby->position[2] -= h13 * 0.00025f;
            } else {
                moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
                if (moby->next_seq != 0xE)
                    anim_start_blended(moby, 0xE, 0, 2);
            }
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(moby, HOVER_ENEMY_COMES_DOWN, -1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended(moby, 0x1A, 0, 0xC);
            }
        }
        break;
    case HOVER_ENEMY_COMES_DOWN:
        vars->air_frames += 1;
        moby_turn_toward_target(moby);
        h12 = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        y12 = moby->position[2];
        floor12 = vars->fight_height;
        diff12 = y12 - h12;
        h12 -= 3.0f;
        if (floor12 != -1.0f && y12 <= floor12) {
            if (group_is_moby_member(moby) == 0) {
                moby_set_state(moby, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (moby->next_seq != 0x1D)
                    anim_start_blended(moby, 0x1D, 0, 2);
            } else {
                vars->volleys = 0;
                group_claim_lead_token(moby);
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (diff12 > 0.05f) {
            math_step_value_toward_target(&moby->position[2], &vars->height_velocity, h12, 0.020000001f, 0.19600002f, 0.20000002f);
        } else {
            STUB_printf(g_str_shooting_enemy_debug, vars->air_frames);
            moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended(moby, 0xE, 0, 2);
        }
        break;
    case HOVER_ENEMY_MOVES_UP_OR_DOWN:
        if (flag_set_first_pending(moby) != 0) {
            *(VecQuad *)vars->hover_place = *(VecQuad *)moby->position;
            if (vars->takes_turns != 0)
                vars->hover_place[2] = vars->fight_height + math_random_float_range(4.0f, 7.0f);
            else
                vars->hover_place[2] = vars->fight_height + math_random_float_range(-3.0f, 3.0f);
        }
        if (fast_vec_dist(moby->position, vars->hover_place) < 0.05f) {
            vars->volleys = 0;
            moby_set_state(moby, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
        }
        vars->air_frames += 1;
        moby_turn_toward_target(moby);
        math_step_value_toward_target(&moby->position[2], &vars->height_velocity, vars->hover_place[2], 0.0050000004f, 0.0050000004f, 0.20000002f);
        break;
    case HOVER_ENEMY_STARTS_FALL:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, HOVER_ENEMY_FALLS, -1);
            if (moby->next_seq != 0xD)
                anim_start_blended(moby, 0xD, 0, 0xC);
        }
        break;
    case HOVER_ENEMY_FALLS:
        if (vars->aim.moby != 0) {
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &vars->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            moby_turn_toward_position(moby, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
            h5 = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            diff5 = moby->position[2] - h5;
            h5 -= 3.0f;
            if (diff5 > 0.05f) {
                math_step_value_toward_target(&moby->position[2], &vars->height_velocity, h5, 0.030000001f, 0.19600002f, 0.3f);
            } else {
                moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
                if (moby->next_seq != 0xE)
                    anim_start_blended(moby, 0xE, 0, 2);
            }
        }
        break;
    case HOVER_ENEMY_LANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != 0x1E)
                anim_start_blended(moby, 0x1E, 0, 5);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        }
        break;
    case HOVER_ENEMY_NOTICES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            moby_set_state(moby, HOVER_ENEMY_TURNS, -1);
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 5);
        }
        break;
    case HOVER_ENEMY_SHOOTS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, -1);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 5);
            } else if (g_hero.damage_source_moby == (u8 *)moby || math_random_int_below(6) == 1) {
                moby_set_state(moby, HOVER_ENEMY_CLAWS, -1);
                if (moby->next_seq != 0x10)
                    anim_start_blended(moby, 0x10, 0, 6);
            }
        }
        dist10 = moby_get_anim_value(moby);
        if (math_is_value_within_step(moby, 17.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
            tgt10 = vars->aim.moby;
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
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                FastVecSub(to_target, pos, joint_pos);
                qcopy(aim_dir, g_default_vector);
                aim_dir[0] = 1.0f;
                matrix_mul_vec3(aim_dir, aim_dir, moby->rot_rows);
                FastVecCross(cross_axis, aim_dir, to_target);
                dot = FastVecDot(aim_dir, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, cross_axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, cross_axis, 0.17453294f);
            } else {
                FastVecSub(aim_dir, pos, joint_pos);
            }
            vec_scale_to_length(aim_dir, aim_dir, 0.40000004f);
            part_spawn_spinning_effect_moby(moby, aim_dir, joint_pos, 0, 0, vars->info.damage);
        } else if (dist10 < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 5);
            } else {
                moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 5);
            }
        }
        dist11 = moby_get_anim_value(moby);
        if (moby->seq == 0x10 && (dist11 <= 5.0f || (dist11 >= 12.0f && dist11 <= 15.0f)))
            vars->claw_hits = 1;
        else
            vars->claw_hits = 0;
        break;
    case HOVER_ENEMY_FLIES_IN:
        if (flag_set_first_pending(moby) != 0) {
            vars->path_position = 0.0f;
            vars->path_velocity = 0.0f;
        }
        if (vars->launched == 0) {
            if (IsPointInCuboid(&g_hero.motion, vars->start_area) != 0)
                vars->launched = 1;
        } else {
            path = (s32 *)g_launch_path_table[vars->launch_path];
            math_step_value_toward_target(&vars->path_position, &vars->path_velocity, (f32)(*path - 1), 0.020000001f, 0.002f, 0.40000004f);
            path_sample_position(path, 0, moby->position, moby->rot, 0, vars->path_position);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            if ((f32)(*path - 1) <= vars->path_position)
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
        }
        break;
    case HOVER_ENEMY_SHOOTS_IN_AIR:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && group_is_moby_member(moby) != 0) {
            vars->volleys += 1;
            if (vars->takes_turns != 0) {
                if (vars->volleys >= 3 && group_pass_lead_token(moby) != 0) {
                    moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                    if (moby->next_seq != 0x1A)
                        anim_start_blended(moby, 0x1A, 0, 0xC);
                }
            } else {
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended(moby, 0x1A, 0, 0xC);
            }
        }
        dist16 = moby_get_anim_value(moby);
        if (math_is_value_within_step(moby, 16.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
            tgt16 = vars->aim.moby;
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
            FastVecSub(aim_dir, pos, joint_pos);
            vec_scale_to_length(aim_dir, aim_dir, 0.40000004f);
            PlayMobySound(0xB, 0, moby);
            part_spawn_spinning_effect_moby(moby, aim_dir, joint_pos, 0, 0, vars->info.damage);
        } else if (dist16 < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
            sx = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            sy = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            sz = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(joint_pos, g_default_vector, 3, 0x808080, 9, 0x4F, 0, 0, sx, sy, sz);
        }
        break;
    }

    st = moby->state;
    if (st == 12 || st == 13 || st == 14 || st == 16) {
        VoicePoolRow *recA;
        recA = VOICE_ROW(vars->hover_sound);
        if ((char *)recA->voice.moby != moby || recA->voice.state == VOICE_FREE)
            vars->hover_sound = PlayMobySound(10, 4, moby);
    } else {
        VoicePoolRow *recB;
        id = vars->hover_sound;
        if (id != -1) {
            recB = VOICE_ROW(id);
            if ((char *)recB->voice.moby == moby && recB->voice.state != VOICE_FREE)
                snd_stop_voice(id);
        }
        vars->hover_sound = -1;
    }
    hover_enemy_update_body_group(moby);
    hover_enemy_tick_timers(moby);
    gfx_add_draw_callback_third(hover_enemy_draw_effects, moby);
}
