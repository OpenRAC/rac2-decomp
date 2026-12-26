#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern int g_spark_slot_pool MACRO_ADDR;
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern int FloatToInt(float), math_random_int_range(int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_set_state(void *, int, int), anim_start_blended(void *, int, int, int);
extern SoundVoices g_sound_state;
extern char g_default_effect_vector[16] MACRO_ADDR;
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
extern void SetDeathBits_us2(void *, int, int);
extern int math_random_int_below(int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int IsPointInCuboid(void *, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int math_is_value_within_step_us2(void *, float);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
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
extern int fast_dec_word_timer(void *timer);
extern int flag_set_second_pending(char *);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void SetDeathBits_us2(void *, int, int);
extern void DeleteMoby(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern char *g_path_table[];
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);

/* A moby's per-frame update: pvars at moby+0x68, a switch on moby+0x95, a switch on the state at
   moby+0x20, then the sound-slot keep-alive on pvars+0x2C4. The template vector is MACRO_ADDR: retail
   schedules its address as one `la`, not a split %hi/%lo pair. func_L00_003BD7E0 is the level twin. */
void hover_enemy_update_us2(Moby *moby)
{
    f32 joint_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 direction[4] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *vars = moby->pvars;
    char *follow_target;
    Moby *shoot_target;
    Moby *shoot_target_b;
    f32 *pos;
    s32 *path;
    int voice_id;
    int mode_a, mode_b, flags, state;
    float ground_height_a, ground_height_b, floor_height, height_b, above_ground_b, ground_height_c, above_ground_c, anim_pos_a, dot, anim_pos_b, anim_pos_c, spawn_x, spawn_y, spawn_z;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (moby->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (vars->waits_for_wake != 0 && flag_is_third_pending_set(moby) == 0)
            break;
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
        mode_a = vars->aim.found;
        if (mode_a == 1 && vars->is_alert != 0) {
            if (fast_dec_word_timer((u8 *)vars + 0x2D0) != 0) {
                moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != mode_a)
                    anim_start_blended(moby, 1, 0, 4);
            }
        } else if (vars->sees_target != 0) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            vars->sees_target = 0;
            if (vars->walk_timer < 300)
                vars->walk_timer = math_random_int_range(0x1E0, 0x258);
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
            moby->anim_speed = 1.0f;
        }
        mode_b = vars->aim.found;
        if (mode_b == 1 && vars->is_alert != 0) {
            moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != mode_b)
                anim_start_blended(moby, 1, 0, 4);
        } else if (vars->walk_timer == 0) {
            moby_set_state(moby, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 10);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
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
            anim_start_blended(moby, 0x19, 0, 4);
        break;
    case HOVER_ENEMY_FIGHTS:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            moby->anim_speed = 1.0f;
        }
        if (vars->aim.found != 1 && moby->state != HOVER_ENEMY_DROPS && moby->state != HOVER_ENEMY_COMES_DOWN && moby->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            vars->walk_timer = math_random_int_range(0x244, 0x258);
            if (vars->keeps_aiming != 0) {
                moby_set_state(moby, HOVER_ENEMY_AIMS, HOVER_ENEMY_WAITS_HIGH);
                if (moby->next_seq != 0xB)
                    anim_start_blended(moby, 0xB, 0, 0x14);
            }
        }
        break;
    case HOVER_ENEMY_IS_HIT:
        if (flag_set_first_pending(moby) != 0)
            vars->info.hit_timer = 0x3C;
        flags = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if ((flags & 1) || vars->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
            SetDeathBits_us2(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if (flags & 2) {
            if (vars->aim.found == 1) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 6);
            } else {
                moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (moby->next_seq != 6)
                    anim_start_blended(moby, 6, 0, 10);
                vars->walk_timer = math_random_int_range(0x244, 0x258);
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
                anim_start_blended(moby, 0x1E, 0, 6);
        }
        break;
    case HOVER_ENEMY_AIMS:
        moby_scale_owner_words_by_angles(0.06981318f, 0.052359886f, moby, &vars->aim_pitch, 0.013089972f, &vars->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        follow_target = vars->aim.moby;
        vars->air_frames += 1;
        if (follow_target != 0) {
            moby_turn_toward_position(moby, follow_target, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &vars->tilt_velocity, 0.016666668f, 0.0f, 0.06666667f);
            math_spring_float_to_goal(moby->rot, 0.0f, &vars->tilt_velocity, 0.016666668f, 0.0f, 0.06666667f);
            ground_height_a = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            if (moby->position[2] - ground_height_a > 0.05f) {
                moby->position[2] -= ground_height_a * 0.00025f;
            } else {
                moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
                if (moby->next_seq != 0xE)
                    anim_start_blended(moby, 0xE, 0, 3);
            }
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(moby, HOVER_ENEMY_COMES_DOWN, -1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended(moby, 0x1A, 0, 0xF);
            }
        }
        break;
    case HOVER_ENEMY_COMES_DOWN:
        vars->air_frames += 1;
        moby_turn_toward_target(moby);
        ground_height_b = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        height_b = moby->position[2];
        floor_height = vars->fight_height;
        above_ground_b = height_b - ground_height_b;
        ground_height_b -= 3.0f;
        if (floor_height != -1.0f && height_b <= floor_height) {
            if (group_is_moby_member(moby) == 0) {
                moby_set_state(moby, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (moby->next_seq != 0x1D)
                    anim_start_blended(moby, 0x1D, 0, 3);
            } else {
                vars->volleys = 0;
                group_claim_lead_token(moby);
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (above_ground_b > 0.05f) {
            math_step_value_toward_target(&moby->position[2], &vars->height_velocity, ground_height_b, 0.016666668f, 0.16333334f, 0.16666667f);
        } else {
            STUB_printf(g_str_hover_enemy_debug, vars->air_frames);
            moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended(moby, 0xE, 0, 3);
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
        math_step_value_toward_target(&moby->position[2], &vars->height_velocity, vars->hover_place[2], 0.004166667f, 0.004166667f, 0.16666667f);
        break;
    case HOVER_ENEMY_STARTS_FALL:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, HOVER_ENEMY_FALLS, -1);
            if (moby->next_seq != 0xD)
                anim_start_blended(moby, 0xD, 0, 0xF);
        }
        break;
    case HOVER_ENEMY_FALLS:
        if (vars->aim.moby != 0) {
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &vars->tilt_velocity, 0.016666668f, 0.0f, 0.06666667f);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            moby_turn_toward_position(moby, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
            ground_height_c = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            above_ground_c = moby->position[2] - ground_height_c;
            ground_height_c -= 3.0f;
            if (above_ground_c > 0.05f) {
                math_step_value_toward_target(&moby->position[2], &vars->height_velocity, ground_height_c, 0.025000002f, 0.16333334f, 0.25f);
            } else {
                moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
                if (moby->next_seq != 0xE)
                    anim_start_blended(moby, 0xE, 0, 3);
            }
        }
        break;
    case HOVER_ENEMY_LANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != 0x1E)
                anim_start_blended(moby, 0x1E, 0, 6);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        }
        break;
    case HOVER_ENEMY_NOTICES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            moby_set_state(moby, HOVER_ENEMY_TURNS, -1);
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 6);
        }
        break;
    case HOVER_ENEMY_SHOOTS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, -1);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 6);
            } else if (g_hero.damage_source_moby == (u8 *)moby || math_random_int_below(6) == 1) {
                moby_set_state(moby, HOVER_ENEMY_CLAWS, -1);
                if (moby->next_seq != 0x10)
                    anim_start_blended(moby, 0x10, 0, 7);
            }
        }
        anim_pos_a = moby_get_anim_value(moby);
        if (math_is_value_within_step_us2(moby, 17.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
            shoot_target = vars->aim.moby;
            if (shoot_target == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                pos = target_pos;
            } else {
                if (shoot_target == 0)
                    break;
                qcopy(target_pos, shoot_target->position);
                pos = target_pos;
                target_pos[2] += shoot_target->bsphere[3] * 0.0009765625f;
            }
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                FastVecSub(to_target, pos, joint_pos);
                qcopy(direction, g_default_effect_vector);
                direction[0] = 1.0f;
                matrix_mul_vec3(direction, direction, moby->rot_rows);
                FastVecCross(axis, direction, to_target);
                dot = FastVecDot(direction, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(direction, direction, axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(direction, direction, axis, 0.17453294f);
            } else {
                FastVecSub(direction, pos, joint_pos);
            }
            vec_scale_to_length(direction, direction, 0.33333334f);
            part_spawn_spinning_effect_moby(moby, direction, joint_pos, 0, 0, vars->info.damage);
        } else if (anim_pos_a < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 6);
            } else {
                moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 6);
            }
        }
        anim_pos_b = moby_get_anim_value(moby);
        if (moby->seq == 0x10 && (anim_pos_b <= 5.0f || (anim_pos_b >= 12.0f && anim_pos_b <= 15.0f)))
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
            path = (s32 *)g_path_table[vars->launch_path];
            math_step_value_toward_target(&vars->path_position, &vars->path_velocity, (f32)(*path - 1), 0.013888889f, 0.0013888889f, 0.33333334f);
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
                        anim_start_blended(moby, 0x1A, 0, 0xF);
                }
            } else {
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended(moby, 0x1A, 0, 0xF);
            }
        }
        anim_pos_c = moby_get_anim_value(moby);
        if (math_is_value_within_step_us2(moby, 16.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
            shoot_target_b = vars->aim.moby;
            if (shoot_target_b == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                pos = target_pos;
            } else {
                if (shoot_target_b == 0)
                    break;
                qcopy(target_pos, shoot_target_b->position);
                pos = target_pos;
                target_pos[2] += shoot_target_b->bsphere[3] * 0.0009765625f;
            }
            FastVecSub(direction, pos, joint_pos);
            vec_scale_to_length(direction, direction, 0.33333334f);
            PlayMobySound(0xB, 0, moby);
            part_spawn_spinning_effect_moby(moby, direction, joint_pos, 0, 0, vars->info.damage);
        } else if (anim_pos_c < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, joint_pos);
            spawn_x = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            spawn_y = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            spawn_z = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(joint_pos, g_default_effect_vector, 4, 0x808080, 9, 0x4F, 0, 0, spawn_x, spawn_y, spawn_z);
        }
        break;
    }

    state = moby->state;
    if (state == 12 || state == 13 || state == 14 || state == 16) {
        VoicePoolRow *voice_a;
        voice_a = VOICE_ROW(vars->hover_sound);
        if ((char *)voice_a->voice.moby != moby || voice_a->voice.state == VOICE_FREE)
            vars->hover_sound = PlayMobySound(10, 4, moby);
    } else {
        VoicePoolRow *voice_b;
        voice_id = vars->hover_sound;
        if (voice_id != -1) {
            voice_b = VOICE_ROW(voice_id);
            if ((char *)voice_b->voice.moby == moby && voice_b->voice.state != VOICE_FREE)
                snd_stop_voice(voice_id);
        }
        vars->hover_sound = -1;
    }
    hover_enemy_update_body_group(moby);
    hover_enemy_tick_timers(moby);
    gfx_register_overlay_draw_callback(hover_enemy_draw_effects, moby);
}
