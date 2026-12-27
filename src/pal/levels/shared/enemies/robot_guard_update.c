#include "names.h"
/* robot_guard_update_pal, the PAL copy of robot_guard_update (levels 12 and 17): the same C at 50 Hz.
 * Timers scale by ((x) * 5 + 2) / 6, per-frame rates by 6/5, and the speed values read from data go through
 * the float form of the same scale, written out where it happens.
 * The kill counter is read through two views of g_robot_kill_counter, as in the template.
 */
#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/robot_guard.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/enemies.h"

extern CheckpointState g_level_checkpoint_l12;

extern int g_robot_kill_counter_gp SDATA(D_L12_001A79F0);
extern u8 g_robot_guard_entry_flags[];
extern int g_current_game_mode_l12[3] __attribute__((sda));
extern int g_robot_kill_counter[] __attribute__((sda));
extern LevelPath *g_paths_l12[];
extern u8 g_robot_guard_effect_offset[8] __attribute__((sda));
extern float g_robot_guard_turn_speed __attribute__((sda));
extern float g_robot_guard_move_speed __attribute__((sda));
extern float g_robot_guard_state_value __attribute__((sda));
extern float g_robot_guard_time_limit __attribute__((sda));
extern float g_robot_guard_max_fall_speed __attribute__((sda));
extern float g_enemy_height_limit __attribute__((sda));
extern float g_robot_guard_height_offset __attribute__((sda));
extern float g_robot_guard_step_limit __attribute__((sda));
extern float g_robot_guard_climb_speed __attribute__((sda));
extern int g_robot_guard_effect_id __attribute__((sda));
extern float g_robot_guard_size_min __attribute__((sda));
extern float g_robot_guard_size_max __attribute__((sda));
extern float g_robot_guard_effect_type __attribute__((sda));
extern int g_robot_guard_effect_count __attribute__((sda));
extern char g_str_debug_ground_height[], g_str_debug_robot_guard[], g_str_debug_initial_distance[];
extern Vec4 g_zero_vector_l12 __attribute__((sda));

extern void robot_guard_init_update_state_pal(void *);
extern void group_try_claim_attack_slot_pal(void *);
extern void moby_init_state_byte_pal(void *);
extern void enemy_move_along_path_keep_height_pal(void *);
extern int AdvanceAlongPath_pal(void *, void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void STUB_printf(char *, ...);
extern void SetDeathBits_pal(void *, int, int);
/* Keeps state 21's transition from cross-jumping into state 23's call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeModeL12Patrol(void *, int, int) __asm__("func_002A7750");
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern int math_is_value_within_step_pal(void *, float);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, int, float);
extern u8 *blast_projectile_spawn_pal(void *, void *, void *, int, float);

/* Updates the robot guard enemy that walks a path (levels 12 and 17): it checks whether it is already destroyed, aims, shoots at the hero, takes hits and dies. */
void robot_guard_update_pal(Moby *moby) {
    RobotGuardVars *state = moby->pvars;
    Vec4A pos;
    u8 matrix[64] __attribute__((aligned(16)));
    Vec4A velocity;
    Vec4A target;
    float distance;
    float angle;
    float limit;
    int i, next;
    int forward, backward;

    if (state->saves_death) {
        u16 id = (u16)moby->uid;
        int value;
        if (g_level_checkpoint_l12.mobys.gone[(s16)id])
            goto destroy;
        value = g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter_gp << 10)];
        if (id & 1)
            value = (value >> 4) & 7;
        else
            value &= 7;
        if (value)
            goto destroy;
    }
    if (g_current_game_mode_l12[0] == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    if (moby->behavior != ROBOT_GUARD_IS_ABSENT) {
        moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        moby->collision = moby->pclass->collision;
    }
    robot_guard_init_update_state_pal(moby);
    distance = vec_distance_xy(state->target->position, moby->position);
    if (distance < 8.0f && !state->hit_kind) {
        state->hit_kind = ROBOT_GUARD_HIT_HERO_NEAR;
        state->hit_timer = 42;
    }
    if (state->hit_kind == ROBOT_GUARD_HIT_DEAD) {
        PlayMobySound(3, 0, moby);
        SpawnExplosion_pal(moby->position, 1, 25, 20, 20, 20, 45, 1, 1.0f, 20.0f, 1, 1, 0, 0);
        if (state->saves_death) {
            u16 id = (u16)moby->uid;
            if (id & 1) {
                if (((g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter_gp << 10)] >> 4) & 7) != 7)
                    g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter_gp << 10)] += 0x10;
            } else {
                if ((g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter[0] << 10)] & 7) != 7)
                    g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter[0] << 10)]++;
            }
        }
        goto deathFinish;
    } else if (state->hit_kind == ROBOT_GUARD_HIT_REACTS || state->hit_kind == ROBOT_GUARD_HIT_DEAD) {
        int damage;
        float oldAngle = moby->rot[2];
        qcopy(&pos, moby->position);
        damage = moby_dispatch_action_by_kind(moby, &state->reaction);
        if (state->move.velocity[2] >= g_robot_guard_time_limit * PAL_SPEED(PER_SEC(1))) {
            STUB_printf(g_str_debug_robot_guard);
            state->move.velocity[2] = 0;
        }
        if (damage & 1) {
            PlayMobySound(3, 0, moby);
            SpawnExplosion_pal(moby->position, 1, 25, 20, 20, 20, 45, 1, 1.0f, 20.0f, 1, 1, 0, 0);
            if (state->saves_death) {
                u16 id = (u16)moby->uid;
                if (id & 1) {
                    u8 *entry = g_robot_guard_entry_flags + (((s16)id >> 1) + (g_robot_kill_counter_gp << 10));
                    if (((*entry >> 4) & 7) != 7)
                        *entry += 0x10;
                } else {
                    u8 *entry = g_robot_guard_entry_flags + (((s16)id >> 1) + (g_robot_kill_counter[0] << 10));
                    if ((*entry & 7) != 7)
                        ++*entry;
                }
            }
deathFinish:
            SetDeathBits_pal(moby, 0, 3);
destroy:
            DeleteMoby(moby);
            return;
        }
        if (damage & 2)
            state->hit_kind = ROBOT_GUARD_HIT_OVER;
        qcopy(moby->position, &pos);
        moby->rot[2] = oldAngle;
    }
    switch (moby->behavior) {
    case ROBOT_GUARD_IS_CALM:
        if (state->sees_hero == 1 || state->hit_kind == ROBOT_GUARD_HIT_REACTS || state->hit_kind == ROBOT_GUARD_HIT_OVER) {
            state->goal_point = state->next_point = -1;
            if (!state->takes_turns) {
                moby_set_state(moby, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            } else {
                group_try_claim_attack_slot_pal(moby);
                if (moby->state != ROBOT_GUARD_CHARGES) {
                    moby_set_state(moby, ROBOT_GUARD_STANDS_READY, ROBOT_GUARD_WAITS_FOR_TURN);
                    state->wait_timer = 667;
                }
            }
        }
        break;
    case ROBOT_GUARD_IS_ABSENT:
        i = state->sees_hero;
        if (i == 1) {
            moby_set_state(moby, ROBOT_GUARD_FOLLOWS_ENTRY_PATH, ROBOT_GUARD_COMES);
            moby->in_view = i;
            moby->flags &= ~MOBY_HIDDEN;
        } else {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        break;
    case ROBOT_GUARD_LOSES_TURN:
        flag_set_second_pending(moby);
        if (moby->state == ROBOT_GUARD_RELOADS && state->hit_kind != ROBOT_GUARD_HIT_REACTS) {
            moby_set_state(moby, ROBOT_GUARD_STANDS_READY, -1);
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 17);
        }
        if (FastDecTimer(&state->wait_timer)) {
            group_release_attack_slot(moby);
            moby_set_state(moby, ROBOT_GUARD_STANDS_READY, ROBOT_GUARD_WAITS_FOR_TURN);
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 17);
        } else if (state->hit_kind == ROBOT_GUARD_HIT_REACTS && moby->state == ROBOT_GUARD_STANDS_READY) {
            moby_set_state(moby, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            state->attack_turn_timer = 125;
        }
        break;
    case ROBOT_GUARD_WAITS_FOR_TURN:
        if (flag_set_second_pending(moby))
            enemy_choose_nearest_visible_path_point(moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->seq != 2 && moby->next_seq != 2)
            anim_start_blended_pal(moby, 2, 0, 17);
        group_try_claim_attack_slot_pal(moby);
        if (state->hit_kind == ROBOT_GUARD_HIT_REACTS) {
            moby_set_state(moby, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            state->attack_turn_timer = 125;
        } else {
            if (state->sees_hero == 1 || state->hit_kind)
                state->alert_timer = 208;
            if (state->sees_hero == 0 && state->hit_kind == ROBOT_GUARD_NOT_HIT && FastDecTimer(&state->alert_timer)) {
                if (moby->next_seq != 0)
                    anim_start_blended_pal(moby, 0, 0, 17);
                moby_set_state(moby, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            }
        }
        break;
    case ROBOT_GUARD_FIGHTS:
        if (flag_set_second_pending(moby)) {
            float turn = g_robot_guard_turn_speed * PAL_ACCEL(PER_SEC_SQ(1));
            float speed = g_robot_guard_move_speed * PAL_SPEED(PER_SEC(1));
            state->move.max_speed = (g_robot_guard_state_value * 5.0f + 2.0f) / 6.0f;
            moby_set_controller_speed_limits(moby, turn, speed, PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(720))));
            state->move.flags |= 0x10;
        }
        if (state->hit_kind == ROBOT_GUARD_HIT_HERO_NEAR) {
            if (moby->behavior != 15)
                moby_set_state(moby, moby->state, 6);
            flag_set_first_pending(moby);
        }
        if (state->takes_turns && FastDecTimer(&state->attack_turn_timer) && state->hit_kind != ROBOT_GUARD_HIT_REACTS) {
            moby_init_state_byte_pal(moby);
            break;
        }
        moby_transform_joint_point(moby, 2, matrix);
        transform_vector(&pos, g_robot_guard_effect_offset, matrix);
        if (moby->behavior != 15 && CollLine(&pos, state->aim.position, 2, moby, 0)) {
            moby_set_state(moby, moby->state, 6);
            flag_set_first_pending(moby);
        }
        if (state->sees_hero == 1 || state->hit_kind)
            state->alert_timer = 208;
        if (state->sees_hero == 0 && state->hit_kind == ROBOT_GUARD_NOT_HIT && FastDecTimer(&state->alert_timer)) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 17);
            moby_set_state(moby, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            break;
        }
        {
            Moby *other = state->target;
            angle = fast_arc_tan(other->position[0] - moby->position[0],
                                  other->position[1] - moby->position[1]);
            StepAngleTowardTarget(&moby->rot[2], 0, angle, PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case ROBOT_GUARD_GOES_TO_POINT: {
        LevelPath *path;
        int flags;
        float oldZ, ground, angle;
        if (flag_set_second_pending(moby)) {
            LevelPath *initialPath;
            float initialDistance;
            state->goal_point = -1;
            initialPath = g_paths_l12[state->path];
            enemy_choose_nearest_visible_path_point(moby);
            initialDistance = fast_vec_dist(moby->position, &initialPath->points[state->path_point]);
            if (initialDistance > 0.5f)
                STUB_printf(g_str_debug_initial_distance, (double)initialDistance);
        }
        if (state->returns_to_path) {
            enemy_move_along_path_keep_height_pal(moby);
            break;
        }
        path = g_paths_l12[state->path];
        if (*(long long *)&state->next_point == -1) {
            state->next_point = -1;
            i = state->path_point - 1;
            next = state->path_point + 1;
            if (i < 0)
                i = path->count - 1;
            if (next == path->count)
                next = 0;
            if (i >= 0 && !CollLine(&path->points[i], state->aim.position, 2, 0, 0))
                state->goal_point = i;
            if (state->goal_point == -1) {
                if (next < path->count && !CollLine(&path->points[next], state->aim.position, 2, 0, 0))
                    state->goal_point = next;
                if (state->goal_point == -1) {
                    int j;
                    for (j = i - 1; j >= 0; j--) {
                        if (!CollLine(&path->points[j], state->aim.position, 2, 0, 0)) {
                            state->goal_point = j;
                            break;
                        }
                    }
                    if (state->goal_point == -1) {
                        for (i = next + 1; i < path->count; i++) {
                            if (!CollLine(&path->points[i], state->aim.position, 2, 0, 0)) {
                                state->goal_point = i;
                                break;
                            }
                        }
                        if (state->goal_point == -1) {
                            moby_set_state(moby, moby->state, 5);
                            flag_set_first_pending(moby);
                            break;
                        }
                    }
                }
            }
            forward = state->goal_point - state->path_point;
            if (forward < 0)
                { int t = forward - 1; forward = t + path->count; }
            backward = state->path_point - state->goal_point;
            if (backward < 0)
                { int t = backward - 1; backward = t + path->count; }
            state->next_point = forward < backward ? state->path_point + 1 : state->path_point - 1;
            if (state->next_point < 0)
                state->next_point = path->count - 1;
            if (state->next_point == path->count)
                state->next_point = 0;
        }
        {
            Moby *other = state->target;
            angle = fast_arc_tan(other->position[0] - moby->position[0],
                                  other->position[1] - moby->position[1]);
            StepAngleTowardTarget(&moby->rot[2], 0, angle, 7.2000003f);
        }
        oldZ = moby->position[2];
        state->move.velocity[2] = 0;
        flags = moby_turn_toward_target_l01_pal(moby, &path->points[state->next_point]);
        ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (flags & 0x20) {
            if (!state->move.ground_material || moby->position[2] - ground > g_enemy_height_limit)
                moby->position[2] = oldZ;
            else if (moby->position[2] < state->min_height)
                moby->position[2] = state->min_height;
            else
                STUB_printf(g_str_debug_ground_height, (double)(moby->position[2] - coll_probe_ground_height_below(moby->position, 0, 0.5f)), moby->uid);
        }
        if (moby->position[2] < path->points[state->next_point].z &&
            path->points[state->next_point].z - moby->position[2] > 0.8f) {
            moby->position[2] += g_robot_guard_climb_speed * PAL_SPEED(PER_SEC(1));
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (moby->position[2] > path->points[state->next_point].z &&
            path->points[state->next_point].z - moby->position[2] < -0.8f) {
            moby->position[2] -= g_robot_guard_climb_speed * PAL_SPEED(PER_SEC(1));
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (flags & 0x80) {
            if (state->goal_point == state->next_point) {
                state->path_point = state->next_point;
                state->next_point = -1;
                moby_set_state(moby, moby->state, 5);
                flag_set_first_pending(moby);
            } else {
                forward = state->goal_point - state->next_point;
                state->path_point = state->next_point;
                if (forward < 0)
                    { int t = forward - 1; forward = t + path->count; }
                backward = state->next_point - state->goal_point;
                if (backward < 0)
                    { int t = backward - 1; backward = t + path->count; }
                state->next_point = forward < backward ? state->next_point + 1 : state->next_point - 1;
                if (state->next_point < 0)
                    state->next_point = path->count - 1;
                if (state->next_point == path->count)
                    state->next_point = 0;
            }
        }
        break;
    }
    }
    switch (moby->state) {
    case ROBOT_GUARD_RESTS:
        if (flag_set_first_pending(moby)) {
            state->move.flags = (state->move.flags & ~0x10) | 1;
            state->move.max_speed = (g_robot_guard_state_value * 0.5f * 5.0f + 2.0f) / 6.0f;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 17);
            state->state_timer = 125;
        }
        if (FastDecTimer(&state->state_timer)) {
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 17);
            moby_set_state(moby, ROBOT_GUARD_PATROLS, -1);
        }
        break;
    case ROBOT_GUARD_FOLLOWS_ENTRY_PATH:
        if (flag_set_first_pending(moby)) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(32)), PAL_SPEED(PER_SEC(32)), PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
            state->move.flags = (state->move.flags & ~0x10) | 1;
            state->entry_point = 1;
        }
        if (AdvanceAlongPath_pal(moby, g_paths_l12[state->entry_path])) {
            moby_set_state(moby, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
            state->move.flags |= 0x10;
        }
        break;
    case ROBOT_GUARD_PATROLS: {
        LevelPath *path;
        int flags;
        float oldZ, ground, heightLimit;
        path = g_paths_l12[state->path];
        if (flag_set_first_pending(moby)) {
            int nextIndex = state->path_point + 1;
            if (nextIndex == path->count)
                state->next_point = 0;
            else
                state->next_point = nextIndex;
            enemy_choose_nearest_visible_path_point(moby);
        }
        if (state->returns_to_path)
            enemy_move_along_path_keep_height_pal(moby);
        oldZ = moby->position[2];
        state->move.velocity[2] = 0;
        flags = moby_turn_toward_target_l01_pal(moby, &path->points[state->next_point]);
        ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (flags & 0x20) {
            if (!state->move.ground_material || moby->position[2] - ground > g_enemy_height_limit)
                moby->position[2] = oldZ;
            else if (moby->position[2] < state->min_height)
                moby->position[2] = state->min_height;
            else
                STUB_printf(g_str_debug_ground_height, (double)(moby->position[2] - coll_probe_ground_height_below(moby->position, 0, 0.5f)), moby->uid);
            heightLimit = path->points[state->next_point].z < oldZ ? path->points[state->next_point].z : oldZ;
            if (moby->position[2] < heightLimit)
                moby->position[2] = heightLimit;
        }
        if (moby->position[2] < path->points[state->next_point].z &&
            path->points[state->next_point].z - moby->position[2] > 0.8f) {
            moby->position[2] += g_robot_guard_climb_speed * PAL_SPEED(PER_SEC(1));
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (moby->position[2] > path->points[state->next_point].z &&
            path->points[state->next_point].z - moby->position[2] < -0.8f) {
            moby->position[2] -= g_robot_guard_climb_speed * PAL_SPEED(PER_SEC(1));
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (flags & 0x80) {
            state->state_timer = 167;
            state->path_point = state->next_point;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 17);
            changeModeL12Patrol(moby, 5, -1);
        }
        break;
    }
    case ROBOT_GUARD_CHARGES:
        if (flag_set_first_pending(moby)) {
            state->state_timer = 33;
            if (moby->next_seq != 8)
                anim_start_blended_pal(moby, 8, 0, 17);
            moby_set_controller_speed_limits(moby, g_robot_guard_turn_speed * PAL_ACCEL(0.000034722223f),
                          g_robot_guard_move_speed * PAL_SPEED(PER_SEC_SQ(7.5f)),
                          PAL_SPEED(PER_SEC(DEG(360))), PAL_SPEED(PER_SEC(DEG(360))));
            state->move.max_speed = (g_robot_guard_state_value * 0.25f * 5.0f + 2.0f) / 6.0f;
        }
        if (FastDecTimer(&state->state_timer) || (distance < 4.0f && state->state_timer < 17)) {
            float turn = g_robot_guard_turn_speed * PAL_ACCEL(PER_SEC_SQ(1));
            float speed = g_robot_guard_move_speed * PAL_SPEED(PER_SEC(1));
            state->move.max_speed = (g_robot_guard_state_value * 5.0f + 2.0f) / 6.0f;
            moby_set_controller_speed_limits(moby, turn, speed, PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(720))));
            if (moby->next_seq != 7)
                anim_start_blended_pal(moby, 7, 0, 17);
            state->state_timer = 17;
            moby_set_state(moby, ROBOT_GUARD_SHOOTS, -1);
        } else {
            moby_transform_joint_point(moby, 2, matrix);
            transform_vector(&pos, g_robot_guard_effect_offset, matrix);
            goto smoke;
        }
        break;
    case ROBOT_GUARD_SHOOTS:
        if (flag_set_first_pending(moby))
            PlayMobySound(3, 0, moby);
        moby_transform_joint_point(moby, 2, matrix);
        transform_vector(&pos, g_robot_guard_effect_offset, matrix);
        angle = fast_arc_tan(state->aim.position[0] - moby->position[0],
                              state->aim.position[1] - moby->position[1]);
        if (math_fabs(fast_subtract_rotations(moby->rot[2], angle)) > PAL_TO_USA_SPEED(PER_SEC(DEG(720)))) {
            float speed = vec_distance_xy(&pos, moby->position);
            vec_scale_to_length(&velocity, moby->rot_rows, speed * 0.02f);
            velocity.z = (state->aim.position[2] - pos.z) * 0.02f;
        }
        if (!math_is_value_within_step_pal(moby, g_robot_guard_step_limit)) {
smoke:
            limit = math_random_float_range(g_robot_guard_size_min, g_robot_guard_size_max);
            i = math_random_int_below(g_robot_guard_effect_count);
            part_spawn_ground_effect(&pos, (int)((g_robot_guard_effect_type * 5.0f + 2.0f) / 6.0f), limit * 0.3f, limit,
                         g_robot_guard_effect_id, 0, i, &g_zero_vector_l12, 0, 0.0f);
            break;
        }
        if (math_fabs(fast_subtract_rotations(moby->rot[2], angle)) > PAL_TO_USA_SPEED(PER_SEC(DEG(720)))) {
            vec_scale_to_length(&velocity, moby->rot_rows, PAL_SPEED(PER_SEC(32)));
            velocity.z = (state->aim.position[2] - pos.z + g_robot_guard_height_offset) * 0.02f;
        } else {
            qcopy(&target, state->aim.position);
            target.z += g_robot_guard_height_offset;
            FastVecSub(&velocity, &target, &pos);
            vec_scale_to_length(&velocity, &velocity, PAL_SPEED(PER_SEC(32)));
        }
        if (velocity.z > g_robot_guard_max_fall_speed * PAL_SPEED(PER_SEC(1)))
            velocity.z = g_robot_guard_max_fall_speed * PAL_SPEED(PER_SEC(1));
        else if (velocity.z < -100.0f)
            velocity.z = -100.0f;
        blast_projectile_spawn_pal(moby, &velocity, &pos, 0, (float)state->info.damage);
        state->state_timer = 42;
        moby_set_state(moby, ROBOT_GUARD_RELOADS, -1);
        break;
    case ROBOT_GUARD_RELOADS:
        if (FastDecTimer(&state->state_timer))
            moby_set_state(moby, ROBOT_GUARD_CHARGES, -1);
        if (state->state_timer < 25 && moby->seq != 3 && moby->next_seq != 3)
            anim_start_blended_pal(moby, 3, 0, 17);
        if (vec_distance_xy(state->aim.position, moby->position) < 8.0f && state->state_timer < 29) {
            if (moby->next_seq != 7)
                anim_start_blended_pal(moby, 7, 0, 17);
            moby_set_state(moby, ROBOT_GUARD_SHOOTS, -1);
        }
        break;
    case ROBOT_GUARD_SWITCHES_OFF:
        if (flag_set_first_pending(moby) && moby->next_seq != 9)
            anim_start_blended_pal(moby, 9, 0, 17);
        if (math_is_value_within_step_pal(moby, 12.5f))
            moby->anim_speed = 0;
        break;
    }
}
