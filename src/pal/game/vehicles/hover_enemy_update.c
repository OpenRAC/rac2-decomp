#include "common.h"
#include "structs/moby.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"

extern int IsPointInCuboid(void *point, int cuboid_index);
extern void euler_rotation_basis(void *, void *);
extern int fast_dec_word_timer(void *);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);

#include "structs/voice.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"

extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_set_state(void *, int, int), anim_start_blended_pal(void *, int, int, int);
extern CollisionHit g_collision_hit;
extern Vec4 g_zero_vector MACRO_ADDR;

extern char g_str_hover_enemy_debug[];
extern void STUB_printf(const char *, ...);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits_pal(void *, int, int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern int math_is_value_within_step_pal(void *, float);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void hover_enemy_update_body_group_pal(char *);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby_pal(char *, void *, void *, int, int, float);
extern void moby_wobble(float, float, char *, char *, float, char *);
extern LevelPath *g_paths[];
extern int moby_dispatch_action_by_kind_pal(char *, char *);

/* hover_enemy_update_pal, the PAL copy of hover_enemy_update: the same C, with the 50 Hz values and scales. */
void hover_enemy_update_pal(Moby *obj)
{
    f32 muzzle_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 aim_dir[4] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *pv = obj->pvars;
    Moby *dive_target;
    Moby *shot_target;
    Moby *volley_target;
    f32 *aim_point;
    LevelPath *path;
    int sound_id;
    int alert_when_waiting, alert_when_moving, hit_flags, final_state;
    float dive_ground_height, descend_height, min_height, height, height_above_ground, swoop_height, swoop_clearance, shot_anim_frame, dot, swipe_anim_frame, volley_anim_frame, sx, sy, sz;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (obj->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (pv->waits_for_wake != 0 && flag_is_third_pending_set(obj) == 0)
            break;
        if (flag_set_second_pending(obj) != 0)
            moby_set_controller_speed_limits(obj, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        alert_when_waiting = pv->aim.found;
        if (alert_when_waiting == 1 && pv->is_alert != 0) {
            if (fast_dec_word_timer(&pv->alert_delay) != 0) {
                moby_set_state(obj, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (obj->next_seq != alert_when_waiting)
                    anim_start_blended_pal(obj, 1, 0, 3);
            }
        } else if (pv->sees_target != 0) {
            moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            pv->sees_target = 0;
            if (pv->walk_timer < 250)
                pv->walk_timer = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(obj) != 0) {
            moby_set_controller_speed_limits(obj, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            obj->anim_speed = 1.0f;
        }
        alert_when_moving = pv->aim.found;
        if (alert_when_moving == 1 && pv->is_alert != 0) {
            moby_set_state(obj, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (obj->next_seq != alert_when_moving)
                anim_start_blended_pal(obj, 1, 0, 3);
        } else if (pv->walk_timer == 0) {
            moby_set_state(obj, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (obj->next_seq != 2)
                anim_start_blended_pal(obj, 2, 0, 8);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(obj) != 0)
            moby_set_controller_speed_limits(obj, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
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
            moby_set_controller_speed_limits(obj, 0.0048f, PAL_SPEED(0.1f), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            obj->anim_speed = 1.0f;
        }
        if (pv->aim.found != 1 && obj->state != HOVER_ENEMY_DROPS && obj->state != HOVER_ENEMY_COMES_DOWN && obj->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            pv->walk_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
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
        hit_flags = moby_dispatch_action_by_kind_pal(obj, &pv->reaction);
        if ((hit_flags & 1) || pv->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks_pal(obj, obj->position, -1, 1.0f, 13.0f);
            SetDeathBits_pal(obj, 0, 3);
            DeleteMoby(obj);
            return;
        }
        if (hit_flags & 2) {
            if (pv->aim.found == 1) {
                moby_set_state(obj, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, 5);
            } else {
                moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (obj->next_seq != 6)
                    anim_start_blended_pal(obj, 6, 0, 8);
                pv->walk_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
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
        moby_wobble(DEG(4), PAL_SPEED(PER_SEC(DEG(180))), obj, &pv->aim_pitch, PAL_SPEED(PER_SEC(DEG(45))), &pv->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        dive_target = pv->aim.moby;
        pv->air_frames += 1;
        if ((char *)dive_target != 0) {
            moby_turn_toward_position(obj, dive_target, &pv->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&obj->rot[1], 0.0f, &pv->tilt_velocity, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
            math_spring_float_to_goal(obj->rot, 0.0f, &pv->tilt_velocity, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
            dive_ground_height = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            if (obj->position[2] - dive_ground_height > 0.05f) {
                obj->position[2] -= dive_ground_height * 0.00025f;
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
        descend_height = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        height = obj->position[2];
        min_height = pv->fight_height;
        height_above_ground = height - descend_height;
        descend_height -= 3.0f;
        if (min_height != -1.0f && height <= min_height) {
            if (group_is_moby_member(obj) == 0) {
                moby_set_state(obj, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (obj->next_seq != 0x1D)
                    anim_start_blended_pal(obj, 0x1D, 0, 2);
            } else {
                pv->volleys = 0;
                group_claim_lead_token(obj);
                moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (height_above_ground > 0.05f) {
            math_step_value_toward_target(&obj->position[2], &pv->height_velocity, descend_height, PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(9.8f)), PAL_SPEED(PER_SEC(10)));
        } else {
            STUB_printf(g_str_hover_enemy_debug, pv->air_frames);
            moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
            if (obj->next_seq != 0xE)
                anim_start_blended_pal(obj, 0xE, 0, 2);
        }
        break;
    case HOVER_ENEMY_MOVES_UP_OR_DOWN:
        if (flag_set_first_pending(obj) != 0) {
            vec_copy(pv->hover_place, obj->position);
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
        math_step_value_toward_target(&obj->position[2], &pv->height_velocity, pv->hover_place[2], PAL_SPEED(PER_SEC_SQ(15)), PAL_SPEED(PER_SEC_SQ(15)), PAL_SPEED(PER_SEC(10)));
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
            math_spring_float_to_goal(&obj->rot[1], 0.0f, &pv->tilt_velocity, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
            euler_rotation_basis(obj->rot_rows, obj->rot);
            moby_turn_toward_position(obj, pv->aim.moby, &pv->turn_velocity, 0.001f, 0.01f, 0.1f);
            swoop_height = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            swoop_clearance = obj->position[2] - swoop_height;
            swoop_height -= 3.0f;
            if (swoop_clearance > 0.05f) {
                math_step_value_toward_target(&obj->position[2], &pv->height_velocity, swoop_height, 0.030000001f, PAL_SPEED(PER_SEC(9.8f)), 0.3f);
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
            moby_set_controller_speed_limits(obj, 0.0048f, PAL_SPEED(0.1f), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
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
            } else if (g_hero.damage_source_moby == obj || math_random_int_below(6) == 1) {
                moby_set_state(obj, HOVER_ENEMY_CLAWS, -1);
                if (obj->next_seq != 0x10)
                    anim_start_blended_pal(obj, 0x10, 0, 6);
            }
        }
        shot_anim_frame = moby_get_anim_value(obj);
        if (math_is_value_within_step_pal(obj, 17.0f) != 0) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            shot_target = pv->aim.moby;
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
            if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
                FastVecSub(to_target, aim_point, muzzle_pos);
                qcopy(aim_dir, &g_zero_vector);
                aim_dir[0] = 1.0f;
                matrix_mul_vec3(aim_dir, aim_dir, obj->rot_rows);
                FastVecCross(axis, aim_dir, to_target);
                dot = FastVecDot(aim_dir, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, 0.17453294f);
            } else {
                FastVecSub(aim_dir, aim_point, muzzle_pos);
            }
            vec_scale_to_length(aim_dir, aim_dir, PAL_SPEED(PER_SEC(20)));
            part_spawn_spinning_effect_moby_pal(obj, aim_dir, muzzle_pos, 0, 0, pv->info.damage);
        } else if (shot_anim_frame < 17.0f && obj->next_seq == 0x1E) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(obj, 0.0048f, PAL_SPEED(0.1f), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
                if (obj->next_seq != 0x1E)
                    anim_start_blended_pal(obj, 0x1E, 0, 5);
            } else {
                moby_set_controller_speed_limits(obj, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
                if (obj->next_seq != 0x1E)
                    anim_start_blended_pal(obj, 0x1E, 0, 5);
            }
        }
        swipe_anim_frame = moby_get_anim_value(obj);
        if (obj->seq == 0x10 && (swipe_anim_frame <= 5.0f || (swipe_anim_frame >= 12.0f && swipe_anim_frame <= 15.0f)))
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
            if (IsPointInCuboid(g_hero.motion.pos, pv->start_area) != 0)
                pv->launched = 1;
        } else {
            path = g_paths[pv->launch_path];
            math_step_value_toward_target(&pv->path_position, &pv->path_velocity, (f32)(path->count - 1), PAL_SPEED(PER_SEC(1)), 0.002f, PAL_SPEED(PER_SEC(20)));
            path_sample_position((int *)path, 0, obj->position, obj->rot, 0, pv->path_position);
            euler_rotation_basis(obj->rot_rows, obj->rot);
            if ((f32)(path->count - 1) <= pv->path_position)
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
        volley_anim_frame = moby_get_anim_value(obj);
        if (math_is_value_within_step_pal(obj, 16.0f) != 0) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            volley_target = pv->aim.moby;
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
            FastVecSub(aim_dir, aim_point, muzzle_pos);
            vec_scale_to_length(aim_dir, aim_dir, PAL_SPEED(PER_SEC(20)));
            PlayMobySound(0xB, 0, obj);
            part_spawn_spinning_effect_moby_pal(obj, aim_dir, muzzle_pos, 0, 0, pv->info.damage);
        } else if (volley_anim_frame < 17.0f && obj->next_seq == 0x1E) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            sx = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            sy = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            sz = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(muzzle_pos, &g_zero_vector, 3, 0x808080, 9, 0x4F, 0, 0, sx, sy, sz);
        }
        break;
    }

    final_state = obj->state;
    if (final_state == 12 || final_state == 13 || final_state == 14 || final_state == 16) {
        VoicePoolRow *sound_record;
        sound_record = VOICE_ROW(pv->hover_sound);
        if ((char *)sound_record->voice.moby != obj || sound_record->voice.state == VOICE_FREE)
            pv->hover_sound = PlayMobySound(10, 4, obj);
    } else {
        VoicePoolRow *old_sound_record;
        sound_id = pv->hover_sound;
        if (sound_id != -1) {
            old_sound_record = VOICE_ROW(sound_id);
            if ((char *)old_sound_record->voice.moby == obj && old_sound_record->voice.state != VOICE_FREE)
                snd_stop_voice(sound_id);
        }
        pv->hover_sound = -1;
    }
    hover_enemy_update_body_group_pal(obj);
    hover_enemy_tick_timers(obj);
    gfx_register_overlay_draw_callback(hover_enemy_draw_effects, obj);
}

/* Sets up the hovering enemy the first time it runs: speeds, sizes, start position and first animation (PAL: 50 Hz timings). */
void hover_enemy_init_pal(Moby *self)
{
    HoverEnemyVars *d = self->pvars;
    d->info.look_range = FloatToInt(15.0f);
    d->info.look_height = FloatToInt(12.0f);
    self->scale *= 1.1f;
    self->flags |= MOBY_OWN_MATRIX | MOBY_MIRRORED;
    d->blocks.move = &d->move.radius;
    d->info.weight=3;
    d->reaction.state=17;
    d->reaction.behavior=4;
    d->reaction.area_path=*(s32 *)&d->unk_220[80];
    d->reaction.air_anim=13;
    d->reaction.big_hit=0.3f;
    d->reaction.small_hit=0.05f;
    d->reaction.rise_speed=PAL_SPEED(PER_SEC(4));
    d->reaction.gravity=0.006f;
    d->reaction.fall_gravity=0.012f;
    d->reaction.radius=0.5f;
    d->reaction.height=0.5f;
    d->reaction.bounce=0.4f;
    d->reaction.speed=0.120000005f;
    if ((float)*(s32 *)&d->unk_2E4[4]>0.0f) d->reaction.min_height=(float)*(s32 *)&d->unk_2E4[4];
    d->move.gravity=0.0f;
    d->move.max_slope=DEG(720);
    d->move.radius=0.8f;
    d->move.clearance=0.5f;
    d->move.max_step_up=0.4f;
    d->move.max_step_down=0.4f;
    d->move.walk_angle=DEG(30);
    d->move.flags|=5;
    moby_set_controller_speed_limits(self,PAL_ACCEL(0.0033333334f),0.120000005f,PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
    qcopy(d->unk_220,self->position);
    *(f32 *)&d->unk_220[16]=1.0f;
    *(f32 *)&d->unk_220[28]=3.0f;
    *(f32 *)&d->unk_220[32]=10.0f;
    *(s32 *)&d->unk_2D4[4]=math_random_int_range(100,583);
    *(f32 *)d->unk_294*=0.017453294f;
    d->unk_220[48]=176;
    d->unk_220[49]=128;
    d->unk_220[50]=64;
    d->hover_sound=1;
    *(f32 *)&d->unk_2B0[12]=0.0f;
    d->air_frames=0;
    qcopy(d->unk_340,self->position);
    d->height_velocity=0.0f;
    d->claw_hits=0;
    *(s32 *)d->unk_2CC=0;
    d->launched=0;
    moby_transform_joint_to_world(self,0,&d->unk_2E4[12]);
    qcopy(d->joint_0,&d->unk_2E4[12]);
    *(f32 *)&d->unk_2E4[20]+=20.0f;
    if (CollLine(d->joint_0,&d->unk_2E4[12],0,self,0))
        *(f32 *)&d->unk_2E4[20]=g_collision_hit.point.f[2];
    d->move.flags|=4;
    self->flags|=MOBY_OWN_MATRIX;
    d->move.max_slope=DEG(720);
    d->move.flags|=1;
    if (d->keeps_aiming==0) {
        if (d->launch_path!=-1) {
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
