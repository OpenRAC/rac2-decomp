#include "common.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/animation.h"
/* mothership_boss_part_update_pal, the PAL copy of mothership_boss_part_update: the same C, where the hero
 * state written in state 4 becomes 8, the three frame counts are scaled to 50 Hz and the
 * age limit 40 becomes 33. Level 23 boss state update: a 21-way state switch, shared
 * cleanup and the attached-object tables. "Boss" is inferred from its behaviour. It reads
 * $gp data (hence -G8) and has its own jump table and constants, so it lives in a unit of
 * its own.
 */
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "structs/levels/mothership_boss_part_update.h"

extern Moby *g_mothership_crowd_mobys[];
extern float g_mothership_height_thresholds[] __attribute__((sda));
extern float g_mothership_surface_radius[] __attribute__((sda));
extern int g_enemy_relocate_count[] __attribute__((sda));
extern int g_boss_player_above_flag[] __attribute__((sda));
extern int g_boss_fight_timer[] __attribute__((sda));
extern int g_boss_camera_timer[] __attribute__((sda));
extern float g_player_target_point[4] __attribute__((sda));
extern float g_boss_hit_point[4] __attribute__((sda));
extern float g_boss_target_pos_a[4] __attribute__((sda));
extern float g_boss_target_pos_b[4] __attribute__((sda));
extern float g_boss_joint_world_pos[4] __attribute__((sda));
extern float g_boss_blended_world_pos[4] __attribute__((sda));
extern float g_camera_eye_l23[];
extern VecQuad g_boss_part_transform_rows[] NOT_SDA;
extern VecQuad g_light_effect_table NOT_SDA;
extern VecQuad g_boss_part_zero_quad NOT_SDA;
extern float g_boss_part_back_offset_scale __attribute__((sda));
extern float g_boss_part_surface_radius_a __attribute__((sda));
extern float g_boss_part_back_offset_scale_b __attribute__((sda));
extern int g_boss_fade_duration_frames __attribute__((sda));
extern int g_boss_part_was_active __attribute__((sda));
extern int g_boss_part_mode_flag __attribute__((sda));
extern float g_boss_drift_active_flag __attribute__((sda));
extern float g_boss_part_third_position_scale __attribute__((sda));
extern int g_boss_part_age_counter __attribute__((sda));
extern int g_boss_part_timer_default __attribute__((sda));
extern int g_boss_part_timer __attribute__((sda));
extern int g_counter_effect_active __attribute__((sda));
extern Moby *g_mothership_boss_moby __attribute__((sda));
extern float g_boss_hero_offset_scale_a __attribute__((sda));
extern float g_boss_hero_offset_scale_b __attribute__((sda));
extern float g_boss_first_measure_a __attribute__((sda));
extern float g_boss_first_measure_b __attribute__((sda));
extern float g_boss_second_measure_a __attribute__((sda));
extern float g_boss_second_measure_b __attribute__((sda));
extern float g_boss_second_measure_limit __attribute__((sda));
extern float g_boss_surface_height __attribute__((sda));
extern float g_boss_second_measure_c __attribute__((sda));
extern int g_boss_part_enable_value __attribute__((sda));
extern float g_boss_timer_base_value __attribute__((sda));
extern float g_boss_timer_value __attribute__((sda));
extern int g_boss_part_phase_value __attribute__((sda));
extern int g_boss_part_age_limit __attribute__((sda));
extern float g_boss_arena_radius __attribute__((sda));
extern int g_boss_part_sound_voice __attribute__((sda));
extern float g_boss_joint_vec_scale __attribute__((sda));
extern float g_boss_blend_position_length __attribute__((sda));
extern float g_boss_timer_mode_limit __attribute__((sda));
extern int g_boss_part_cooldown_frames __attribute__((sda));
extern int g_boss_half_time_frames __attribute__((sda));
extern int g_boss_part_index __attribute__((sda));
extern float g_boss_blast_range __attribute__((sda));
extern int g_charged_blast_timer_l23 __attribute__((sda));
extern float g_mothership_max_health __attribute__((sda));
extern int g_boss_part_hit_counter[] __attribute__((sda));
extern int g_boss_player_seen_flag __attribute__((sda));

extern void cancel_hero_item_animation_pal(void);
extern int charged_shot_get_for_owner(Moby *);
extern void charged_shot_release(Moby *, int);
extern void boss_turn_gun_toward_target_pal(char *);
extern void mothership_project_point_onto_surface(char *, float);
extern void mothership_update_gun_pick_target(char *);
extern void mothership_tick_timers(char *);
extern void mothership_relatch_first_measure(char *, float *);
extern void mothership_relatch_second_measure(char *, float *);
extern void mothership_mark_held(char *);
extern void mothership_set_timer_value(float);
extern void mothership_disable_part_flags(char *);
extern void mothership_free_effect_handles(void);
extern void mothership_spring_second_measure_pal(char *);
extern void mothership_clear_speed(char *);
extern void mothership_ease_value_to_target_pal(char *);
extern void mothership_release_effect_handles(char *);
/* Action-helper inputs were checked against retail. Their discarded result
   declarations remain hypotheses where no deliberate result bank is observable. */
extern void mothership_update_pal(u8 *);
extern void mothership_fire_gun_at_target_pal(char *);
extern void FollowWaypointPath_pal(char *, float);
extern void mothership_update_shield_fade_pal(char *);
extern int UpdateAimTurn_pal(char *, char *);
extern int mothership_fire_weapon_pal(char *, char *);
extern void mothership_update_energy_barrier_pal(char *);
extern void boss_drift_along_path(char *);
extern void mothership_update_charged_blast_pal(char *);
extern void boss_update_effect_pools(char *);
extern void boss_update_damage_phases_pal(char *);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern void hero_reset_position_and_direction_pal(char *, char *, int, int);
extern int hero_set_move_state_l22_pal(int, int);
extern char *effect_create_attached(char *, char *);

/* Runs the Mothership boss part: keeps track of the hero, the aim point and the timers, then handles each boss state (flying, firing, hit, dying). (PAL) */
void mothership_boss_part_update_pal(Moby *object)
{
    char direction[16] __attribute__((aligned(16)));
    float jointMatrix[16] __attribute__((aligned(16)));
    char jointOffset[16] __attribute__((aligned(16)));
    char blendedPosition[16] __attribute__((aligned(16)));
    char localPosition[16] __attribute__((aligned(16)));
    MothershipVars *state = object->pvars;
    char *jointPosition = 0;
    Moby *enemy = 0;
    float height, distance;
    unsigned int mode = 0;
    int wasActive = 0;

    mothership_update_pal(object);
    if (g_boss_part_age_counter > 200)
        return;
    g_boss_drift_active_flag = 0.0f;
    fast_dec_word_timer((char *)g_boss_fight_timer);
    wasActive = state->was_active;
    g_boss_part_was_active = wasActive != 0;
    if (!wasActive && state->hatch_index != -1)
        g_counter_effect_active = 1;
    else
        g_counter_effect_active = 0;
    if (!g_mothership_boss_moby)
        return;
    boss_turn_gun_toward_target_pal((char *)object);
    state->was_active = 0;
    FastVecScale((char *)g_player_target_point, g_hero.moby->rot_rows[2], g_boss_hero_offset_scale_a);
    FastVecAdd((char *)g_player_target_point, g_player_target_point, ((char *)g_hero.motion.pos));
    FastVecScale((char *)g_boss_hit_point, g_hero.moby->rot_rows[2], g_boss_hero_offset_scale_b);
    FastVecAdd((char *)g_boss_hit_point, g_boss_hit_point, ((char *)g_hero.motion.pos));
    qcopy(state->aim_end,((char *)g_hero.motion.pos));
    mothership_project_point_onto_surface(state->aim_end, 0.0f);
    qcopy(state->aim_start,object->position);
    mothership_project_point_onto_surface(state->aim_start, 0.0f);
    {
        float playerHeight = gravity_get_center_distance(((char *)g_hero.motion.pos)) - g_mothership_surface_radius[0];
        state->target_height = playerHeight;
        g_boss_player_above_flag[0] = state->height_offset < playerHeight;
    }
    FastVecSub(direction, state->aim_end, state->aim_start);
    state->target_distance = FastVecLength(direction);
    mothership_update_gun_pick_target((char *)object);
    state->arena_distance = fast_vec_dist(object->position, ((char *)g_hero.motion.pos));
    moby_transform_joint_to_world((char *)object, 0x2a, jointOffset);
    moby_transform_joint_point((char *)object, 0x27, jointMatrix);
    FastVecScale((char *)g_boss_joint_world_pos, jointMatrix, g_boss_joint_vec_scale);
    FastVecAdd((char *)g_boss_joint_world_pos, g_boss_joint_world_pos, jointOffset);
    jointPosition = (char *)jointMatrix + 0x30;
    FastVecSub(blendedPosition, g_player_target_point, jointPosition);
    vec_scale_to_length(blendedPosition, blendedPosition, g_boss_blend_position_length);
    FastVecAdd((char *)g_boss_blended_world_pos, jointPosition, blendedPosition);
    state->path_is_clear = 0;
    if (state->arena_distance < g_boss_timer_mode_limit)
        state->path_is_clear = !CollLine(g_boss_blended_world_pos, g_player_target_point, 0x10, g_hero.moby, 0);
    if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0])) {
        fast_dec_word_timer((char *)&g_boss_part_timer);
        if (object->state == 7 &&
            (!state->path_is_clear || !object->in_view || g_boss_timer_base_value + 40.0f < state->arena_distance) &&
            !g_boss_part_timer && !state->shots_left) {
            g_boss_part_timer = g_boss_part_timer_default;
            moby_set_state(g_mothership_crowd_mobys[g_boss_part_index], 6, 0);
            g_boss_part_index = (g_boss_part_index + 1) % 25;
        }
    }
    state->target_is_visible = 0;
    mode = object->state;
    if (mode != 4 && (state->arena_distance < g_boss_timer_mode_limit || mode == 16) &&
        (state->target_distance >= g_boss_blast_range || state->target_height <= state->height_offset))
        state->target_is_visible = moby_check_target_point_from_offset((char *)object, g_hero.motion.pos);
    mode = object->state;
    switch (mode) {
    case 4:
        mothership_disable_part_flags((char *)object);
        g_hero.move_lock_timer = 8;
        if (moby_enters_state(object)) {
            mothership_free_effect_handles();
            FadeToBlack(g_boss_fade_duration_frames);
        } else {
            char transform[64] __attribute__((aligned(16)));
            char secondPosition[16] __attribute__((aligned(16)));
            char thirdPosition[16] __attribute__((aligned(16)));

            if (g_boss_fade_duration_frames / 2 < object->state_time) {
                boss_update_damage_phases_pal((char *)object);
            } else if (object->state_time == g_boss_fade_duration_frames / 2 - 4) {
                FadeToBlack(1);
                qcopy(transform+0x00,g_boss_part_transform_rows);
                qcopy(transform+0x10,&g_boss_part_transform_rows[1]);
                qcopy(transform+0x20,&g_boss_part_transform_rows[2]);
                qzero_nc(transform + 0x30);
                mat_get_euler_angles((float *)transform, localPosition);
                SetCamera5Pose((char *)g_camera_eye_l23, localPosition, 1, 0, 0);
            } else if (g_boss_fade_duration_frames / 2 - 4 < object->state_time) {
                FadeToBlack(1);
                qcopy((transform + 0x00) ,object->rot_rows);
                qcopy((transform + 0x10) ,object->rot_rows[1]);
                qcopy((transform + 0x20) ,object->rot_rows[2]);
                qzero_nc(transform + 0x30);
                mat_get_euler_angles((float *)transform, localPosition);
                FastVecScale(secondPosition, object->rot_rows, -g_boss_part_back_offset_scale_b);
                FastVecAdd(secondPosition, secondPosition, object->position);
                mothership_project_point_onto_surface(secondPosition, 0.0f);
                hero_reset_position_and_direction_pal(secondPosition, localPosition, 0x6f, 0);
                cam_set_pose_rotation(localPosition);
                FastVecScale(thirdPosition, object->rot_rows, -g_boss_part_back_offset_scale);
                FastVecAdd(thirdPosition, thirdPosition, object->position);
                mothership_project_point_onto_surface(thirdPosition, g_boss_part_surface_radius_a);
                cam_set_pose_position(thirdPosition);
                qzero(&g_boss_part_zero_quad);
                qzero(&g_light_effect_table);
            } else {
                FadeToBlack(1);
            }
        }
        ++object->state_time;
        return;
    case 2:
        if (moby_enters_state(object)) {
            mothership_relatch_first_measure((char *)object, &g_boss_first_measure_b);
            mothership_relatch_second_measure((char *)object, &g_boss_surface_height);
            if (!state->joint27_part.attached)
                AttachManipulator(object, 0x27, &state->joint27_part);
            state->body_turn = 1.4726216f;
            build_axis_rotation_quaternion(state->joint27_part.quat.f, 1, 1.4726216f);
        }
        break;
    case 3:
        qcopy(state->target_position,g_boss_target_pos_a);
        state->clear_target = ((char *)state->target_position);
        FollowWaypointPath_pal((char *)object, state->height_offset);
        mothership_release_effect_handles((char *)object);
        moby_set_state(object, 7, 1);
        break;
    case 1:
        mothership_mark_held((char *)object);
        if (moby_enters_state(object)) {
            state->clear_target = g_boss_target_pos_a;
            mothership_relatch_first_measure((char *)object, &g_boss_first_measure_b);
            mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
        }
        if (fast_vec_dist(state->aim_start, g_boss_target_pos_a) < 10.0f)
            moby_set_state(object, 3, 0);
        else
            FollowWaypointPath_pal((char *)object, state->height_offset);
        break;
    case 7:
        mothership_mark_held((char *)object);
        fast_dec_word_timer(&state->part_cooldown);
        if (moby_enters_state(object)) {
            mothership_relatch_first_measure((char *)object, &g_boss_first_measure_a);
            mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
            mothership_set_timer_value(g_boss_timer_base_value + math_random_float_range(5.0f, 45.0f));
        }
        if (state->hatch_index == -1) {
            moby_set_state(object, 6, 1);
            break;
        }
        if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0]) && !state->part_cooldown) {
            if (g_boss_part_hit_counter[0] % 3 == 2)
                mothership_set_timer_value(g_boss_timer_base_value);
            else
                mothership_set_timer_value(g_boss_timer_base_value + math_random_float_range(25.0f, 55.0f));
            moby_set_state(object, 8, 1);
            ++g_boss_part_hit_counter[0];
        } else {
            boss_drift_along_path((char *)object);
            if (object->state_time % 480 == 0) {
                if (g_enemy_relocate_count[0] < 4)
                    mothership_set_timer_value(g_boss_timer_base_value + 60.0f);
                else
                    mothership_set_timer_value(g_boss_timer_base_value + math_random_float_range(-4.0f, 80.0f));
            }
        }
        break;
    case 8:
        mothership_mark_held((char *)object);
        moby_enters_state(object);
        if (g_boss_timer_value - 6.0f <= state->target_distance && state->target_distance <= g_boss_timer_value + 6.0f)
            moby_set_state(object, 9, 1);
        else
            boss_drift_along_path((char *)object);
        break;
    case 9:
        if (moby_enters_state(object)) {
            boss_drift_along_path((char *)object);
            mothership_relatch_second_measure((char *)object, &g_boss_second_measure_b);
            state->timer_598 = PAL_FRAMES(g_boss_part_phase_value);
            PlayMobySound(6, 0, object);
        } else if (state->is_rising) {
            if (state->timer_598 <= 0) {
                moby_set_state(object, 10, 1);
            } else {
                if (state->timer_598 == PAL_FRAMES(g_boss_part_phase_value)) {
                    int next;
                    int i;
                    PlayMobySound(0, 0, object);
                    next = g_boss_part_index;
                    for (i = 0; i < 4; ++i) {
                        char jointVector[16] __attribute__((aligned(16)));
                        float matrix[16] __attribute__((aligned(16)));
                        char thirdPosition[16] __attribute__((aligned(16)));
                        char extraPosition[16] __attribute__((aligned(16)));

                        enemy = g_mothership_crowd_mobys[next];
                        moby_set_state(enemy, 2, 0);
                        next = (next + 1) % 25;
                        moby_transform_joint_to_world((char *)object, i + 30, jointVector);
                        moby_transform_joint_point((char *)object, i + 30, matrix);
                        FastVecScale(localPosition, (char *)matrix + 0x20, -16.0f);
                        qcopy_nc(extraPosition, jointVector);
                        mothership_project_point_onto_surface(extraPosition, 0.0f);
                        FastVecSub(thirdPosition, extraPosition, state->aim_start);
                        FastVecScale(thirdPosition, thirdPosition, g_boss_part_third_position_scale);
                        FastVecAdd(localPosition, localPosition, thirdPosition);
                        FastVecAdd(jointVector, state->aim_start, localPosition);
                        mothership_project_point_onto_surface(jointVector, 0.0f);
                        qcopy(((char *)enemy->rot_rows[0]) ,object->rot_rows);
                        qcopy(((char *)enemy->rot_rows[1]) ,object->rot_rows[1]);
                        qcopy(((char *)enemy->rot_rows[2]) ,object->rot_rows[2]);
                        qcopy(((char *)enemy->position) ,jointVector);
                    }
                }
                fast_dec_word_timer(&state->timer_598);
            }
        }
        break;
    case 10:
        if (state->hatch_index == -1)
            mothership_mark_held((char *)object);
        if (moby_enters_state(object))
            mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
        if (state->height_offset > g_boss_second_measure_limit) {
            int enable;
            int i;
            char **children;
            char **links;
            state->timer_598 = 0;
            state->shots_left = 4;
            moby_set_state(object, 11, 1);
            enable = g_boss_part_enable_value;
            links = state->links;
            children = state->children;
            for (i = 0; i < 5; ++i) {
                if (*children) {
                    qcopy_nc(*children + 0xc0, *links + 0xc0);
                    qcopy_nc(*children + 0xd0, *links + 0xd0);
                    qcopy_nc(*children + 0xe0, *links + 0xe0);
                    qcopy_nc(*children + 0x10, *links + 0x10);
                    (((Moby *)(*children))->flags) &= 0xbff9;
                    ((Moby *)(*children))->collision = ((Moby *)*children)->pclass->collision;
                    if (enable)
                        (((Moby *)(*children))->flags) &= 0xffbe;
                }
                ++links;
                ++children;
            }
        }
        break;
    case 11:
        if (moby_enters_state(object))
            mothership_set_timer_value(g_boss_timer_base_value);
        if (state->hatch_index == -1)
            mothership_mark_held((char *)object);
        if (state->is_rising && !state->timer_598 && !state->shots_left) {
            int i;
            char **children = state->children;
            for (i = 0; i < 5; ++i, ++children) {
                if (*children) {
                    ((Moby *)(*children))->collision = 0;
                    (((Moby *)(*children))->flags) |= 0x41;
                }
            }
            state->part_cooldown = g_boss_part_cooldown_frames;
            if (object->in_view && state->path_is_clear) {
                moby_set_state(object, 13, 2);
                g_boss_part_sound_voice = PlayMobySound(8, 4, object);
                g_boss_part_mode_flag = 0;
            } else {
                moby_set_state(object, 7, 1);
            }
        } else if (state->shots_left && !state->timer_598) {
            mothership_fire_gun_at_target_pal((char *)object);
        }
        boss_drift_along_path((char *)object);
        break;
    case 13:
        mothership_mark_held((char *)object);
        if (object->state_time)
            moby_set_state(object, 14, 2);
        boss_drift_along_path((char *)object);
        break;
    case 14:
        mothership_mark_held((char *)object);
        if (object->state_time >= 33)
            moby_set_state(object, 15, 2);
        boss_drift_along_path((char *)object);
        break;
    case 15:
        mothership_mark_held((char *)object);
        moby_enters_state(object);
        if (object->state_time >= 33) {
            if (g_boss_part_sound_voice != -1) {
                snd_stop_voice(g_boss_part_sound_voice);
                g_boss_part_sound_voice = -1;
            }
            moby_set_state(object, 7, 1);
        }
        break;
    case 12:
        if (!state->timer_598 && !state->shots_left) {
            moby_set_state(object, 16, 2);
            state->part_cooldown = g_boss_part_cooldown_frames;
        } else if (state->shots_left && !state->timer_598) {
            mothership_fire_gun_at_target_pal((char *)object);
        }
        break;
    case 19:
        if (moby_enters_state(object)) {
            mothership_relatch_second_measure((char *)object, &g_boss_second_measure_c);
        } else if (object->state_time > PAL_FRAMES(g_boss_part_age_limit)) {
            moby_set_state(object, 7, 0);
        }
        if (state->height_offset > g_mothership_height_thresholds[0])
            boss_drift_along_path((char *)object);
        break;
    case 5:
        if (moby_enters_state(object)) {
            state->clear_target = g_boss_target_pos_b;
            mothership_relatch_first_measure((char *)object, &g_boss_first_measure_a);
        } else if (fast_vec_dist(state->aim_start, g_boss_target_pos_b) > 1.0f) {
            FollowWaypointPath_pal((char *)object, state->height_offset);
        } else {
            moby_set_state(object, 17, 2);
        }
        break;
    case 6:
        mothership_mark_held((char *)object);
        if (moby_enters_state(object)) {
            state->clear_target = g_boss_target_pos_a;
            mothership_relatch_first_measure((char *)object, &g_boss_first_measure_a);
            mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
        } else if (fast_vec_dist(state->aim_start, g_boss_target_pos_a) > 1.0f) {
            FollowWaypointPath_pal((char *)object, state->height_offset);
        } else {
            moby_set_state(object, 16, 2);
        }
        break;
    case 16:
        if (moby_enters_state(object))
            mothership_relatch_second_measure((char *)object, &g_boss_surface_height);
        if (g_boss_arena_radius + g_boss_arena_radius * 0.62f < state->target_distance) {
            mothership_release_effect_handles((char *)object);
            if (!state->has_started) {
                fast_dec_word_timer(&state->part_cooldown);
                if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0]) && !state->part_cooldown) {
                    moby_set_state(object, 12, 2);
                    state->timer_598 = 0;
                    state->shots_left = 4;
                }
            }
        } else if (!g_boss_player_seen_flag) {
            if (((MothershipVars *)((Moby *)(*(char **)(&state->held)))->pvars)->info.health < g_mothership_max_health ||
                state->target_distance < g_boss_arena_radius * 0.5f) {
                mothership_update_energy_barrier_pal((char *)object);
                g_boss_player_seen_flag = 1;
            } else {
                fast_dec_word_timer(&state->part_cooldown);
                if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0]) && !state->part_cooldown) {
                    moby_set_state(object, 12, 2);
                    state->timer_598 = 0;
                    state->shots_left = 4;
                }
            }
        } else {
            mothership_update_energy_barrier_pal((char *)object);
        }
        break;
    case 20:
        mothership_release_effect_handles((char *)object);
        if (moby_update_hit_reaction(object, &state->reaction.fade.timer) & 1) {
            moby_set_state(object, 4, 0);
            g_hero.state.current = HERO_STATE_IDLE;
            cancel_hero_item_animation_pal();
            release_moby_animation_slot((LvlSlotCtx *)g_hero.moby, &g_hero.giant_clank_shoot_anim);
            g_hero.giant_clank_shoots = 0;
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
            g_charged_blast_timer_l23 = 0;
            return;
        }
    case 0:
    default:
        break;
    }
    state->is_stunned = 0;
    {
        int i;
        for (i = 0; i < 5; ++i) {
            Moby *child = (((StatePointer *)((char *)state + (0x36c + i * 4)))->value);
            if (child && !child->parts_left)
                child->parts_left = 0x3ff;
        }
    }
    boss_update_effect_pools((char *)object);
    mothership_tick_timers((char *)object);
    {
        int i;
        LinkTable *links = state->links;
        for (i = 0; i < 5; ++i) {
            if (links->entry[i]) {
                moby_copy_joint_transform_to_object(object, links->entry[i], i + 1, 0);
                (((Moby *)links->entry[i])->flags) &= 0xfff9;
                (((Moby *)links->entry[i])->flags) |= 0x4000;
            }
        }
    }
    if (state->held) {
        moby_copy_joint_transform_to_object(object, state->held, 0x22, 0);
        (((Moby *)(*(char **)(&state->held)))->flags) &= 0xfff9;
        (((Moby *)(*(char **)(&state->held)))->flags) |= 0x800;
        if (state->hatch_index == -1 && (object->state == 16 || object->state == 12))
            (((Moby *)(*(char **)(&state->held)))->flags) |= 0x4000;
        else
            (((Moby *)(*(char **)(&state->held)))->flags) &= 0xbfff;
    } else {
        object->flags |= MOBY_TAKES_HITS;
    }
    if (state->held_child) {
        moby_copy_joint_transform_to_object(object, state->held_child, 0x22, 0);
        (((Moby *)(*(char **)(&state->held_child)))->flags) &= 0xfff9;
        (((Moby *)(*(char **)(&state->held_child)))->flags) &= 0xbfff;
        (((Moby *)(*(char **)(&state->held_child)))->flags) |= 0x100;
    }
    mothership_update_shield_fade_pal((char *)object);
    qcopy(localPosition ,g_player_target_point);
    UpdateAimTurn_pal((char *)object, localPosition);
    mothership_fire_weapon_pal((char *)object, localPosition);
    mothership_update_charged_blast_pal((char *)object);
    if (!state->effect)
        state->effect = effect_create_attached((char *)object, object->position);
    else
        moby_store_position_in_pvars((u8 *)state->effect, object->position);
    mothership_spring_second_measure_pal((char *)object);
    if (g_boss_drift_active_flag != 0.0f)
        mothership_ease_value_to_target_pal((char *)object);
    else
        mothership_clear_speed((char *)object);
    if (player_slot_has_object((unsigned int)g_hero.moby) && g_boss_player_seen_flag &&
        (object->state == 16 || object->state == 12) && g_boss_arena_radius < state->arena_distance) {
        char *attachment = (char *)charged_shot_get_for_owner(g_hero.moby) + 0x10;
        height = gravity_get_center_distance(attachment) - g_mothership_surface_radius[0];
        distance = fast_vec_dist(attachment, g_boss_target_pos_a);
        if (distance < g_boss_arena_radius * 0.6f && height < g_boss_surface_height - 2.0f) {
            SpawnExplosion_pal(attachment, 0, 15, 10, 15, 15, 15, 1, 2.0f, 20.0f, 0, 0, 0, 0);
            charged_shot_release(g_hero.moby, 1);
        }
    }
    fast_dec_word_timer((char *)g_boss_camera_timer);
    if (g_boss_camera_timer[0])
        actuator_play_pattern(0x2b);
}
