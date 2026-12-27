#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/render.h"

extern int IsPointInCuboid(void *point, int cuboid_index);
extern void euler_rotation_basis(void *, void *);
extern int fast_dec_word_timer(void *);
extern int math_is_value_within_step(struct Moby *moby, float mark);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);

extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern LevelPath *g_paths_l00[];
extern char g_str_shooting_enemy_debug[];
extern void STUB_printf(const char *, ...);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits(void *, int, int);
extern void moby_set_state(void *, int, int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby(char *, void *, void *, int, int, float);
extern void moby_wobble(float, float, char *, char *, float, char *);

/* shooting_enemy_update_pal, the PAL copy of shooting_enemy_update: the same C, with the 50 Hz rates and timers. */
void shooting_enemy_update_pal(Moby *moby)
{
    f32 muzzle_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 shot_velocity[4] __attribute__((aligned(16)));
    f32 turn_axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *vars = moby->pvars;
    Moby *turn_target;
    Moby *shot_target;
    Moby *volley_target;
    f32 *aim_point;
    LevelPath *path;
    int voice_slot;
    int idle_mode, walk_mode, damage_flags, st;
    float landing_ground_z, descend_goal_z, stop_z, height, clearance, ground_z, ground_clearance, shot_anim_frame, dot, melee_anim_frame, volley_anim_frame, spark_size_a, spark_size_b, spark_drift;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (moby->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (vars->waits_for_wake != 0 && flag_is_third_pending_set(moby) == 0)
            break;
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        idle_mode = vars->aim.found;
        if (idle_mode == 1 && vars->is_alert != 0) {
            if (fast_dec_word_timer(&vars->alert_delay) != 0) {
                moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != idle_mode)
                    anim_start_blended(moby, 1, 0, 3);
            }
        } else if (vars->sees_target != 0) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            vars->sees_target = 0;
            if (vars->walk_timer < 250)
                vars->walk_timer = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby->anim_speed = 1.0f;
        }
        walk_mode = vars->aim.found;
        if (walk_mode == 1 && vars->is_alert != 0) {
            moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != walk_mode)
                anim_start_blended(moby, 1, 0, 3);
        } else if (vars->walk_timer == 0) {
            moby_set_state(moby, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 8);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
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
            moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby->anim_speed = 1.0f;
        }
        if (vars->aim.found != 1 && moby->state != HOVER_ENEMY_DROPS && moby->state != HOVER_ENEMY_COMES_DOWN && moby->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 8);
            vars->walk_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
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
        damage_flags = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if ((damage_flags & 1) || vars->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
            SetDeathBits(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if (damage_flags & 2) {
            if (vars->aim.found == 1) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 5);
            } else {
                moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (moby->next_seq != 6)
                    anim_start_blended(moby, 6, 0, 8);
                vars->walk_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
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
        moby_wobble(DEG(4), PAL_SPEED(PER_SEC(DEG(180))), moby, &vars->aim_pitch, PAL_SPEED(PER_SEC(DEG(45))), &vars->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        turn_target = vars->aim.moby;
        vars->air_frames += 1;
        if ((char *)turn_target != 0) {
            moby_turn_toward_position(moby, turn_target, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &vars->tilt_velocity, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
            math_spring_float_to_goal(moby->rot, 0.0f, &vars->tilt_velocity, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
            landing_ground_z = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            if (moby->position[2] - landing_ground_z > 0.05f) {
                moby->position[2] -= landing_ground_z * 0.00025f;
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
        descend_goal_z = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        height = moby->position[2];
        stop_z = vars->fight_height;
        clearance = height - descend_goal_z;
        descend_goal_z -= 3.0f;
        if (stop_z != -1.0f && height <= stop_z) {
            if (group_is_moby_member(moby) == 0) {
                moby_set_state(moby, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (moby->next_seq != 0x1D)
                    anim_start_blended(moby, 0x1D, 0, 2);
            } else {
                vars->volleys = 0;
                group_claim_lead_token(moby);
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (clearance > 0.05f) {
            math_step_value_toward_target(&moby->position[2], &vars->height_velocity, descend_goal_z, PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(9.8f)), PAL_SPEED(PER_SEC(10)));
        } else {
            STUB_printf(g_str_shooting_enemy_debug, vars->air_frames);
            moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended(moby, 0xE, 0, 2);
        }
        break;
    case HOVER_ENEMY_MOVES_UP_OR_DOWN:
        if (flag_set_first_pending(moby) != 0) {
            vec_copy(vars->hover_place, moby->position);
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
        math_step_value_toward_target(&moby->position[2], &vars->height_velocity, vars->hover_place[2], PAL_SPEED(PER_SEC_SQ(15)), PAL_SPEED(PER_SEC_SQ(15)), PAL_SPEED(PER_SEC(10)));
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
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &vars->tilt_velocity, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
            euler_rotation_basis(moby->rot_rows, moby->rot);
            moby_turn_toward_position(moby, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
            ground_z = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            ground_clearance = moby->position[2] - ground_z;
            ground_z -= 3.0f;
            if (ground_clearance > 0.05f) {
                math_step_value_toward_target(&moby->position[2], &vars->height_velocity, ground_z, 0.030000001f, PAL_SPEED(PER_SEC(9.8f)), 0.3f);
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
            moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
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
            } else if (g_hero.damage_source_moby == moby || math_random_int_below(6) == 1) {
                moby_set_state(moby, HOVER_ENEMY_CLAWS, -1);
                if (moby->next_seq != 0x10)
                    anim_start_blended(moby, 0x10, 0, 6);
            }
        }
        shot_anim_frame = moby_get_anim_value(moby);
        if (math_is_value_within_step(moby, 17.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
            shot_target = vars->aim.moby;
            if (shot_target == g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                aim_point = target_pos;
            } else {
                if (shot_target == 0)
                    break;
                qcopy(target_pos, shot_target->position);
                aim_point = target_pos;
                target_pos[2] += shot_target->bsphere[3] * 0.0009765625f;
            }
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                FastVecSub(to_target, aim_point, muzzle_pos);
                qcopy(shot_velocity, &g_zero_vector_l00);
                shot_velocity[0] = 1.0f;
                matrix_mul_vec3(shot_velocity, shot_velocity, moby->rot_rows);
                FastVecCross(turn_axis, shot_velocity, to_target);
                dot = FastVecDot(shot_velocity, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(shot_velocity, shot_velocity, turn_axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(shot_velocity, shot_velocity, turn_axis, 0.17453294f);
            } else {
                FastVecSub(shot_velocity, aim_point, muzzle_pos);
            }
            vec_scale_to_length(shot_velocity, shot_velocity, PAL_SPEED(PER_SEC(20)));
            part_spawn_spinning_effect_moby(moby, shot_velocity, muzzle_pos, 0, 0, vars->info.damage);
        } else if (shot_anim_frame < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 5);
            } else {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 5);
            }
        }
        melee_anim_frame = moby_get_anim_value(moby);
        if (moby->seq == 0x10 && (melee_anim_frame <= 5.0f || (melee_anim_frame >= 12.0f && melee_anim_frame <= 15.0f)))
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
            if (IsPointInCuboid(g_hero.motion.pos, vars->start_area) != 0)
                vars->launched = 1;
        } else {
            path = g_paths_l00[vars->launch_path];
            math_step_value_toward_target(&vars->path_position, &vars->path_velocity, (f32)(path->count - 1), PAL_ACCEL(PER_SEC_SQ(50)), PAL_ACCEL(PER_SEC_SQ(5)), PAL_SPEED(PER_SEC(20)));
            path_sample_position((int *)path, 0, moby->position, moby->rot, 0, vars->path_position);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            if ((f32)(path->count - 1) <= vars->path_position)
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
        volley_anim_frame = moby_get_anim_value(moby);
        if (math_is_value_within_step(moby, 16.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
            volley_target = vars->aim.moby;
            if (volley_target == g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                aim_point = target_pos;
            } else {
                if (volley_target == 0)
                    break;
                qcopy(target_pos, volley_target->position);
                aim_point = target_pos;
                target_pos[2] += volley_target->bsphere[3] * 0.0009765625f;
            }
            FastVecSub(shot_velocity, aim_point, muzzle_pos);
            vec_scale_to_length(shot_velocity, shot_velocity, PAL_SPEED(PER_SEC(20)));
            PlayMobySound(0xB, 0, moby);
            part_spawn_spinning_effect_moby(moby, shot_velocity, muzzle_pos, 0, 0, vars->info.damage);
        } else if (volley_anim_frame < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
            spark_size_a = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            spark_size_b = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            spark_drift = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(muzzle_pos, &g_zero_vector_l00, 3, 0x808080, 9, 0x4F, 0, 0, spark_size_a, spark_size_b, spark_drift);
        }
        break;
    }

    st = moby->state;
    if (st == 12 || st == 13 || st == 14 || st == 16) {
        VoicePoolRow *held_voice;
        held_voice = VOICE_ROW(vars->hover_sound);
        if ((char *)held_voice->voice.moby != moby || held_voice->voice.state == VOICE_FREE)
            vars->hover_sound = PlayMobySound(10, 4, moby);
    } else {
        VoicePoolRow *ending_voice;
        voice_slot = vars->hover_sound;
        if (voice_slot != -1) {
            ending_voice = VOICE_ROW(voice_slot);
            if ((char *)ending_voice->voice.moby == moby && ending_voice->voice.state != VOICE_FREE)
                snd_stop_voice(voice_slot);
        }
        vars->hover_sound = -1;
    }
    hover_enemy_update_body_group(moby);
    hover_enemy_tick_timers(moby);
    gfx_add_draw_callback_third(hover_enemy_draw_effects, moby);
}
